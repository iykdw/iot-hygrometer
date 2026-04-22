#include <Arduino.h>
#include <Wire.h>
#include "Adafruit_SHT31.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <Arduino_JSON.h>
//#include <driver/rtc_io.h>
#include <esp_sleep.h>
#include "esp_wifi.h"
#include "esp_bt.h"

const char *ssid = "";
const char *password = ""; 

bool enableHeater = false;
Adafruit_SHT31 sht31 = Adafruit_SHT31();

HTTPClient http;

String brrr_url = "";

const int wakeup_sec = 50; // wake up after 10 seconds

void setup() {
  //Serial.begin(9600);
  if (! sht31.begin(0x44)) {   // Set to 0x45 for alternate i2c addr
    //Serial.println("Couldn't find SHT31");
  }
}

void loop() {
  /*Serial.println();
  Serial.println("******************************************************");
  Serial.print("Connecting to ");
  Serial.println(ssid);*/

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    //Serial.print(".");
  }

  /*Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());*/

  JSONVar payload;
  payload["id"] = "123";

  float t = sht31.readTemperature();
  float h = sht31.readHumidity();

  if (! isnan(t)) {  // check if 'is not a number'
    //Serial.print("Temp *C = "); Serial.print(t); Serial.print("\t\t");
    payload["temperature"] = String(t, 2);
  } else { 
    //Serial.println("Failed to read temperature");
  }
  
  if (! isnan(h)) {  // check if 'is not a number'
    //Serial.print("Hum. % = "); Serial.println(h);
    payload["humidity"] = String(h, 2);
  } else { 
    //Serial.println("Failed to read humidity");
  }

  WiFiClient client;
  HTTPClient http;

  char buffer[100];
  char floatTemp[8];
  char floatHum[8];
  dtostrf(t, 3, 1, floatTemp);
  dtostrf(h, 3, 1, floatHum);
  //Serial.println(floatTemp);
  //Serial.println(floatHum);
  snprintf(buffer, sizeof(buffer), "Humidity is %s%% and temperature is %sº.", floatHum, floatTemp);
  //Serial.println(buffer);

  http.begin(client, brrr_url);
  //http.addHeader("Content-Type", "application/json");
  int HttpResponseCode = http.POST(buffer);
  //Serial.println(HttpResponseCode);
  
  WiFi.disconnect();
  esp_wifi_stop();
  esp_wifi_deinit();
  pinMode(SS, INPUT_PULLUP );
  pinMode(6, INPUT_PULLUP );
  pinMode(4, INPUT_PULLUP );
  pinMode(8, INPUT_PULLUP );
  pinMode(9, INPUT_PULLUP );
  pinMode(1, INPUT_PULLUP );
  pinMode(2, INPUT_PULLUP );
  pinMode(3, INPUT_PULLUP );
  pinMode(0, INPUT_PULLUP );
  pinMode(5, INPUT_PULLUP );
  sleep(100);
  esp_sleep_enable_timer_wakeup(wakeup_sec * 1000000);
  esp_deep_sleep_start();
}
