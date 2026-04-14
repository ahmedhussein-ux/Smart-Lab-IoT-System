#define BLYNK_TEMPLATE_ID "TMPL2nkr8R1xu"
#define BLYNK_TEMPLATE_NAME "ProjectIT"
#define BLYNK_AUTH_TOKEN "FfZ6jiGF0fznS7gKDVuqbchYyEG5fGeU"

#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "YourNetworkName";
char pass[] = "YourPassword";

#define DHTPIN 15
#define DHTTYPE DHT11
#define GAS_PIN 34
#define SOUND_PIN 35
#define BUZZER_PIN 13
#define RGB_R_PIN 25
#define RGB_G_PIN 26
#define RGB_B_PIN 27

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;


BLYNK_WRITE(V4) {
  digitalWrite(BUZZER_PIN, param.asInt());
}

BLYNK_WRITE(V6) {
  int r = param[0].asInt();
  int g = param[1].asInt();
  int b = param[2].asInt();
  analogWrite(RGB_R_PIN, r);
  analogWrite(RGB_G_PIN, g);
  analogWrite(RGB_B_PIN, b);
}

void sendSensorData() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  int gasValue = analogRead(GAS_PIN);
  int soundValue = analogRead(SOUND_PIN);

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  Blynk.virtualWrite(V0, t);
  Blynk.virtualWrite(V1, h);
  Blynk.virtualWrite(V2, gasValue);
  Blynk.virtualWrite(V3, soundValue);

  if (gasValue > 2500) {
    Blynk.logEvent("gas_alert", "Danger! Gas Detected!");
    digitalWrite(BUZZER_PIN, HIGH);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  display.println("--- SMART LAP ---");
  display.print("Temp: "); display.print(t); display.println(" C");
  display.print("Humi: "); display.print(h); display.println(" %");
  display.print("Gas:  "); display.println(gasValue);
  display.print("Sound:"); display.println(soundValue);
  display.display();
}

void setup() {
  Serial.begin(115200);
  
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RGB_R_PIN, OUTPUT);
  pinMode(RGB_G_PIN, OUTPUT);
  pinMode(RGB_B_PIN, OUTPUT);
  
  dht.begin();

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
  }
  
  Blynk.begin(auth, ssid, pass);
  display.clearDisplay();
  
  timer.setInterval(2000L, sendSensorData);
}

void loop() {
  Blynk.run();
  timer.run();
}