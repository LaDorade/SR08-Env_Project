# SR08 Env Project

## Install

### General

MQTT Broker:

- Mosquitto `apt-get install mosquitto mosquitto-clients`

### Python

Dependencies:

- Python3 `apt-get install pip3`
- `pip3 install pySerial paho-mqtt Blynklib

### Arduino & ESP

Platformio IDE in VSCode:

- blynkkk/Blynk@^1.3.2
- adafruit/Adafruit Unified Sensor@^1.1.15
- adafruit/DHT sensor library@^1.4.6

## Get Started

### Rasp

- Setup Blynk Token in ".env" file
- Launch the python script on esp

### Arduino

- Connect serial port to the PC
- Upload "main_arduino" to the card
- Connect the card to serial port of the PI

### ESP

- Upload "main_esp" to your ESP8266
- Start the ESP to send data to the PI over your network

### Blynk

See your results !
