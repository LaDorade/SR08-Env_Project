import os
import serial
import paho.mqtt.client as mqtt
import BlynkLib
import threading

BLYNK_AUTH = os.environ.get('BLYNK_TOKEN')
SERIAL_PORT = '/dev/ttyACM0'
MQTT_TOPIC_TEMP = "sr08/env"


def on_message(client, userdata, msg):
    valeur = msg.payload.decode()
    print(f"Reçu de l'ESP via MQTT: {valeur}")
    blynk.virtual_write(1, valeur)

def main() -> None:
    blynk = BlynkLib.Blynk(BLYNK_AUTH)

    client = mqtt.Client()
    client.on_message = on_message
    client.connect("localhost", 1883, 60)
    client.subscribe(MQTT_TOPIC_TEMP)
    client.loop_start()

    try:
        ser = serial.Serial(SERIAL_PORT, 9600, timeout=1)
        while True:
            blynk.run()
            
            # handle serial as JSON obj
            # send to blynk
            if ser.in_waiting > 0:
                line = ser.readline().decode('utf-8').strip()
                if "DUST" in line:
                    dust_val = line.split(":")[1]
                    blynk.virtual_write(2, dust_val)

    except KeyboardInterrupt:
        client.loop_stop()


if __name__ == "__main__":
    main()