# ESP32 Govee H5075 MQTT Home Assistant

An Arduino-based project for integrating a Govee H5075 temperature and humidity sensor with Home Assistant using MQTT and BLE (Bluetooth Low Energy) on an ESP32 microcontroller.

## Overview

This project enables seamless integration of a Govee H5075 wireless sensor into Home Assistant through:
- **Bluetooth Low Energy (BLE)** scanning to read sensor data
- **MQTT** protocol for communication with Home Assistant
- **MQTT Auto-Discovery** for automatic sensor registration in Home Assistant
- Real-time monitoring of temperature, humidity, and battery level

## Features

✅ **Automatic Sensor Detection** - MQTT auto-discovery configuration for Home Assistant  
✅ **BLE Communication** - Direct Bluetooth communication with Govee H5075 sensor  
✅ **Real-time Data** - Temperature, humidity, and battery percentage readings  
✅ **Stable Connection** - Automatic MQTT reconnection and BLE scanning  
✅ **JSON Formatting** - Proper data serialization using ArduinoJson library  

## Hardware Requirements

- **ESP32 Development Board** (with BLE support)
- **Govee H5075** temperature/humidity sensor
- **WiFi Network** (2.4GHz)
- **MQTT Broker** (Home Assistant with Mosquitto or similar)

## Software Requirements

### Arduino Libraries
- `WiFi.h` - WiFi connectivity
- `PubSubClient.h` - MQTT client library
- `BLEDevice.h`, `BLEScan.h` - Bluetooth Low Energy support
- `ArduinoJson.h` - JSON serialization

Install these libraries via Arduino IDE Library Manager:
