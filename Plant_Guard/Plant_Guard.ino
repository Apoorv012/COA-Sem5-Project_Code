#define BLYNK_TEMPLATE_ID "TMPL3v81ddjJ0"
#define BLYNK_TEMPLATE_NAME "Plant Guard"
#define BLYNK_AUTH_TOKEN "dB_Em6gKQe9UZyegKVka9b9ifj-Kv_03"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include "DHT.h"

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "APOORV-PC 3856";
char pass[] = "plant guard";


#define DHTPIN 22
#define DHTTYPE DHT11
#define LED_PIN 23          // LED for moisture
#define MOISTURE_PIN 34     // Analog moisture sensor

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

unsigned long lastAlert = 0;   // For rate-limiting notifications

void sendSensorData() {
  Serial.println(Blynk.connected() ? "Blynk: ONLINE" : "Blynk: OFFLINE");

  float h = dht.readHumidity();
  float t = dht.readTemperature();
  int moisture = 4096 - analogRead(MOISTURE_PIN);  // 0=Dry, 4096=Wet

  Blynk.virtualWrite(V2, t);
  Blynk.virtualWrite(V3, h);
  Blynk.virtualWrite(V4, moisture);

  Serial.println("Temp: " + String(t) + "°C");
  Serial.println("Humidity: " + String(h) + "%");
  Serial.println("Moisture: " + String(moisture));
  Serial.println("-------------------");

  // ---------------------------------------------------------
  // 🌡 TEMPERATURE ALERT
  // ---------------------------------------------------------
  if (t > 31 && millis() - lastAlert > 60000) {
    Blynk.logEvent("temp_high", "Temperature too high! Bring the plant inside.");
    Serial.println("High Temp Event SENT!");
    lastAlert = millis();
  }

  // ---------------------------------------------------------
  // 💧 MOISTURE LED LOGIC
  // ---------------------------------------------------------
  if (moisture < 300) {
    digitalWrite(LED_PIN, HIGH);   // Soil dry → LED ON
    Serial.println("Water is too low!");
  } else {
    digitalWrite(LED_PIN, LOW);    // Soil OK → LED OFF
  }
}

void setup() {
  Serial.begin(9600);
  Serial.println("Starting the Code!");

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  pinMode(MOISTURE_PIN, INPUT);

  dht.begin();

  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, pass);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.println(WiFi.localIP());

  // Connect to BLR1 region
  Blynk.config(auth, "blr1.blynk.cloud", 8080);
  Blynk.connect();

  timer.setInterval(3000L, sendSensorData);
}

void loop() {
  Blynk.run();
  timer.run();
}
