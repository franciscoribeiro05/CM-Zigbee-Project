# CM-Zigbee-Project
## Arduino Nesso N1 Configuration

Upload [`arduino/main.ino`](arduino/main.ino) to the Arduino Nesso N1.

Before uploading, change these values in the `CONFIGURATION` block at the top of the file:

| Value | Description |
|---|---|
| `WIFI_SSID` | Wi-Fi network name (2.4 GHz only) |
| `WIFI_PASSWORD` | Wi-Fi password |
| `MQTT_HOST` | IP address of the machine running the MQTT broker |
| `MQTT_PORT` | MQTT broker port (default: `1883`) |
| `MQTT_ID` | Client ID, unique for each board |
| `SENSOR_NAME` | Name of the temperature sensor in Zigbee2MQTT |
| `PLUG_NAME` | Name of the smart plug in Zigbee2MQTT |
