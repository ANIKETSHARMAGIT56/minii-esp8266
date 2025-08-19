#define ENABLE_USER_AUTH
#define ENABLE_JSON
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <FirebaseClient.h>
#include <ESP8266HTTPClient.h>

// --- Wi-Fi credentials ---
#define WIFI_SSID     "aniket"
#define WIFI_PASSWORD "aniket9799"
void callOnCallFunction();

// --- Firebase credentials ---
#define API_KEY       "AIzaSyD-lnauMtphSy5bzPjJjPkHMqXet4WiGJc"
#define USER_EMAIL    "aniketsh.me@gmail.com"
#define USER_PASS     "aniketsh.me@gmail.com"
#define FUNCTION_URL  "https://us-central1-minii-network.cloudfunctions.net/getAllAnimations"






void processData(AsyncResult &aResult) {

  if (!aResult.isResult())
    return;

  if (aResult.isEvent()) {

    Firebase.printf("Event task: %s, msg: %s, code: %d\n", aResult.uid().c_str(),
                    aResult.eventLog().message().c_str(), aResult.eventLog().code());
    if (aResult.eventLog().code()==10) {
      Serial.println("called");
      callOnCallFunction();
    }
  }
  if (aResult.isDebug())
    Firebase.printf("Debug task: %s, msg: %s\n", aResult.uid().c_str(), aResult.debug().c_str());

  if (aResult.isError())
    Firebase.printf("Error task: %s, msg: %s, code: %d\n", aResult.uid().c_str(), aResult.error().message().c_str(),
                    aResult.error().code());

  if (aResult.available()) {
    // Log the task and payload
    Firebase.printf("task: %s, payload: %s\n", aResult.uid().c_str(), aResult.c_str());
  }
}
// --- Firebase objects ---
firebase_ns::FirebaseApp app;
WiFiClientSecure ssl_client;
using AsyncClient = AsyncClientClass;
AsyncClient aClient(ssl_client);
UserAuth user_auth(API_KEY, USER_EMAIL, USER_PASS);

// --- Setup ---
void setup() {
  Serial.begin(115200);


  // Connect to Wi-Fi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\n✅ Connected to WiFi!");

  // Configure SSL client
  ssl_client.setInsecure();


  // Initialize Firebase auth
  initializeApp(aClient, app, getAuth(user_auth), processData, "authTask");
}

// --- Cloud Function Call ---



// --- Main Loop ---
void loop() {
  app.loop();
}
