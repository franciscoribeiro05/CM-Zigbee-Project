#include <Arduino_Nesso_N1.h>
#include <stdio.h>
#include <WiFi.h>
#include <M5Unified.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// ===================== CONFIGURATION (edit these) =====================
// Wi-Fi network (2.4 GHz only)
static const char* WIFI_SSID     = "YOUR_WIFI_SSID";
static const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// MQTT broker
static const char*    MQTT_HOST = "192.168.x.x";      // IP address of the machine running the broker
static const uint16_t MQTT_PORT = 1883;
static const char*    MQTT_ID   = "arduino-nesson1";  // must be unique for each board

// Device names (friendly_name) in Zigbee2MQTT
#define SENSOR_NAME "sensor-temperatura"
#define PLUG_NAME   "tomada"
// ======================================================================

static const char* TOPIC_SENSOR   = "zigbee2mqtt/" SENSOR_NAME;
static const char* TOPIC_PLUG     = "zigbee2mqtt/" PLUG_NAME;
static const char* TOPIC_PLUG_GET = "zigbee2mqtt/" PLUG_NAME "/get";
static const char* TOPIC_PLUG_SET = "zigbee2mqtt/" PLUG_NAME "/set";

static const float NO_TEMP     = -100.0f;
static const int   NO_HUMIDITY = -1;

static NessoDisplay display;

static char buf[32];
static float temp = NO_TEMP;
static int humidity = NO_HUMIDITY;
static bool is_plug_on = false;
static bool display_number = false;
static bool current_key1_state;
static bool prev_key1_state;
static int humidity_prev;
static float temp_prev;
static bool is_plug_on_prev;

static WiFiClient wifiClient;
static PubSubClient mqtt(wifiClient);

static void onMqttMessage(char* topic, byte* payload, unsigned int len) {
  JsonDocument doc;
  if (deserializeJson(doc, payload, len)) return;

  if (strcmp(topic, TOPIC_SENSOR) == 0) {
    if (!doc["temperature"].isNull()) temp = doc["temperature"].as<float>();
    if (!doc["humidity"].isNull())    humidity = (int)roundf(doc["humidity"].as<float>());
  } else if (strcmp(topic, TOPIC_PLUG) == 0) {
    const char* st = doc["state"];
    if (st) is_plug_on = (strcmp(st, "ON") == 0);
  }
}

static void mqtt_service() {
  static bool inited = false;
  static unsigned long lastTry = 0;

  if (WiFi.status() != WL_CONNECTED) return;

  if (!inited) {
    mqtt.setServer(MQTT_HOST, MQTT_PORT);
    mqtt.setBufferSize(1024);
    mqtt.setCallback(onMqttMessage);
    inited = true;
  }

  if (!mqtt.connected()) {
    if (lastTry && millis() - lastTry < 3000) return;
    bool ok = mqtt.connect(MQTT_ID);
    lastTry = millis();
    if (ok) {
      mqtt.subscribe(TOPIC_SENSOR);
      mqtt.subscribe(TOPIC_PLUG);
      mqtt.publish(TOPIC_PLUG_GET, "{\"state\":\"\"}");
      Serial.println("MQTT connected");
    } else {
      Serial.print("MQTT failed, rc=");
      Serial.println(mqtt.state());
    }
    return;
  }
  mqtt.loop();
}

void display1() {
  display.fillScreen(TFT_WHITE);
  display.setTextColor(TFT_BLACK);

  if (temp == NO_TEMP) snprintf(buf, sizeof(buf), "Temp: -- C");
  else                 snprintf(buf, sizeof(buf), "Temp: %.1f C", temp);
  display.drawString(buf, display.width() / 2, display.height() / 4);

  if (humidity == NO_HUMIDITY) snprintf(buf, sizeof(buf), "Humidity: -- %%");
  else                         snprintf(buf, sizeof(buf), "Humidity: %d %%", humidity);
  display.drawString(buf, display.width() / 2, 3 * display.height() / 4);
}

void display2() {
  display.fillScreen(is_plug_on ? TFT_GREEN : TFT_RED);
}

void updateScreen() {
  if (!display_number) display1();
  else                 display2();
}

void toggle_plug() {
  mqtt.publish(TOPIC_PLUG_SET, "{\"state\":\"TOGGLE\"}");
}

void setup() {
  Serial.begin(115200);
  pinMode(KEY1, INPUT_PULLUP);

  auto cfg = M5.config();
  M5.begin(cfg);
  display.begin();
  display.setRotation(1);
  display.setTextDatum(MC_DATUM);
  display.fillScreen(TFT_WHITE);
  display.setTextSize(2);

  updateScreen();

  current_key1_state = digitalRead(KEY1) == HIGH;
  prev_key1_state = current_key1_state;

  Serial.println("Connecting to Wi-Fi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  humidity_prev = humidity;
  temp_prev = temp;
  is_plug_on_prev = is_plug_on;
  current_key1_state = digitalRead(KEY1);

  mqtt_service();

  M5.update();
  auto t = M5.Touch.getDetail();
  if (t.wasPressed()) {
    toggle_plug();
  }

  if (prev_key1_state != current_key1_state) {
    if (prev_key1_state && !current_key1_state) {
      display_number = !display_number;
      updateScreen();
    }
    prev_key1_state = current_key1_state;
  }

  if (!display_number) {
    if (temp != temp_prev || humidity != humidity_prev) updateScreen();
  } else {
    if (is_plug_on != is_plug_on_prev) updateScreen();
  }

  delay(50);
}
