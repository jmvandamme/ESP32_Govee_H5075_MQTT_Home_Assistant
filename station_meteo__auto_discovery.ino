#include <WiFi.h>
#include <PubSubClient.h>
#include <BLEDevice.h>
#include <BLEScan.h>
#include <ArduinoJson.h>

// --- CONFIGURATION À REMPLIR ---
const char* ssid = "wifi_ssid";
const char* password = "wifi_password";
const char* mqtt_server = "mqtt_server"; // Ex: 192.168.1.50
const char* mqtt_user = "mqtt_user";
const char* mqtt_pass = "mqtt_passwords";

const char* TARGET_MAC    = "aa:aa:aa:aa:aa:aa"; // govee mac adresse
const char* DEVICE_ID     = "govee_xxxx";

WiFiClient espClient;
PubSubClient client(espClient);

float last_temp = 0, last_hum = 0;
int last_batt = 0;
bool newData = false;

// --- FONCTION DISCOVERY (L'AMBASSADEUR HA) ---
void sendDiscovery() {
    char buffer[800];
    DynamicJsonDocument doc(1024);

    // Bloc de l'appareil (Commun aux 3 capteurs)
    StaticJsonDocument<250> devDoc;
    JsonObject dev = devDoc.to<JsonObject>();
    dev["ids"][0] = DEVICE_ID;
    dev["name"]   = "Capteur Serre Govee";
    dev["mf"]     = "Govee";
    dev["mdl"]    = "H5075";

    const char* state_topic = "homeassistant/sensor/govee/state";

    // 1. CONFIG TEMPÉRATURE
    doc.clear();
    doc["name"]     = "Température";
    doc["stat_t"]   = state_topic;
    doc["unit_of_meas"] = "°C";
    doc["dev_cla"]  = "temperature";
    doc["state_class"] = "measurement";
    doc["val_tpl"]  = "{{ value_json.temperature }}";
    doc["uniq_id"]  = "42a5_t";
    doc["device"]   = dev;
    serializeJson(doc, buffer);
    client.publish("homeassistant/sensor/govee_T/config", buffer, true);

    // 2. CONFIG HUMIDITÉ
    doc.clear();
    doc["name"]     = "Humidité";
    doc["stat_t"]   = state_topic;
    doc["unit_of_meas"] = "%";
    doc["dev_cla"]  = "humidity";
    doc["state_class"] = "measurement";
    doc["val_tpl"]  = "{{ value_json.humidity }}";
    doc["uniq_id"]  = "42a5_h";
    doc["device"]   = dev;
    serializeJson(doc, buffer);
    client.publish("homeassistant/sensor/govee_H/config", buffer, true);

    // 3. CONFIG BATTERIE
    doc.clear();
    doc["name"]     = "Batterie";
    doc["stat_t"]   = state_topic;
    doc["unit_of_meas"] = "%";
    doc["dev_cla"]  = "battery";
    doc["ent_cat"]  = "diagnostic";
    doc["val_tpl"]  = "{{ value_json.battery }}";
    doc["uniq_id"]  = "42a5_bat";
    doc["device"]   = dev;
    serializeJson(doc, buffer);
    client.publish("homeassistant/sensor/govee_B/config", buffer, true);

    Serial.println(">>> Discovery MQTT envoyé !");
}

// --- CALLBACK BLE (DÉCODAGE INDEX 26) ---
class MyAdvertisedDeviceCallbacks: public BLEAdvertisedDeviceCallbacks {
    void onResult(BLEAdvertisedDevice advertisedDevice) {
        if (advertisedDevice.getAddress().toString() == TARGET_MAC) {
            uint8_t* payload = advertisedDevice.getPayload();
            if (advertisedDevice.getPayloadLength() >= 30) {
                // Décodage spécifique H5075
                uint32_t val = (payload[26] << 16) | (payload[27] << 8) | payload[28];
                last_temp = ((float)(val / 1000) / 10.0) - 0.2;
                last_hum  = (float)(val % 1000) / 10.0;
                last_batt = payload[29];
                newData = true;
            }
        }
    }
};

void reconnect() {
    while (!client.connected()) {
        Serial.print("Connexion MQTT...");
        if (client.connect(DEVICE_ID, mqtt_user, mqtt_pass)) {
            Serial.println("OK");
            sendDiscovery(); // On renvoie la config à chaque connexion
        } else {
            Serial.print("Erreur rc="); Serial.print(client.state());
            delay(5000);
        }
    }
}

void setup() {
    Serial.begin(115200);
    
    // Connexion WiFi
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
    Serial.println("\nWiFi OK");

    // Configuration MQTT
    client.setServer(mqtt_server, 1883);
    client.setBufferSize(1024); // CRUCIAL : Augmente la taille max des messages

    // Initialisation BLE
    BLEDevice::init("");
    BLEScan* pBLEScan = BLEDevice::getScan();
    pBLEScan->setAdvertisedDeviceCallbacks(new MyAdvertisedDeviceCallbacks(), false);
    pBLEScan->setActiveScan(true);
}

void loop() {
    if (!client.connected()) reconnect();
    client.loop();

    // Scan de 5 secondes
    BLEDevice::getScan()->start(5, false);
    
    if (newData) {
        StaticJsonDocument<128> root;
        root["temperature"] = last_temp;
        root["humidity"]    = last_hum;
        root["battery"]     = last_batt;
        
        char data[128];
        serializeJson(root, data);
        client.publish("homeassistant/sensor/govee/state", data);
        
        Serial.printf("Envoyé : %.1f°C | %.1f%% | Bat: %d%%\n", last_temp, last_hum, last_batt);
        newData = false;
    }
    
    BLEDevice::getScan()->clearResults();
    delay(10000); 
}
