#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>
#include <Arduino.h>
#include <WiFi.h>
#include <driver/rtc_io.h>
#include <esp_sleep.h>
#include "esp_wifi.h"
#include "esp_bt.h"

const char *ssid = "";
const char *password = ""; 

#define DHTPIN 10

#define DHTTYPE    DHT11
DHT_Unified dht(DHTPIN, DHTTYPE);

uint32_t delayMS;

const int wakeup_sec = 10; // wake up after 10 seconds

void goSleep()
{      
  WiFi.disconnect();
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
  esp_wifi_stop();
  esp_wifi_deinit();
  sleep(100);

  // enable timer to wake up the controller
  esp_sleep_enable_timer_wakeup(wakeup_sec * 1000000ULL);
  esp_deep_sleep_start(); // go to sleep in that place
}

void setup() {
  Serial.begin(9600);
  dht.begin();
}

void loop() {
  sensors_event_t event;
  Serial.println();
  Serial.println("******************************************************");
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());

  dht.temperature().getEvent(&event);

  // Get humidity event and print its value.
  dht.humidity().getEvent(&event);
  if (isnan(event.relative_humidity)) {
    Serial.println(F("Error reading humidity!"));
  }
  else {
    Serial.print(F("Humidity: "));
    Serial.print(event.relative_humidity);
    Serial.println(F("%"));
  }
  sleep(10000);
  goSleep();
}
