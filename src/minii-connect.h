//
// Created by aniket on 7/28/25.
//

#ifndef MINII_CONNECT_H
#define MINII_CONNECT_H


#define ENABLE_USER_AUTH
#define ENABLE_JSON
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <FirebaseClient.h>
#include <ESP8266HTTPClient.h>

#include <utility>

#define WIFI_SSID     "aniket"
#define WIFI_PASSWORD "aniket9799"

#define FIREBASE_API_KEY       "AIzaSyD-lnauMtphSy5bzPjJjPkHMqXet4WiGJc"
#define FIREBASE_USER_EMAIL    "aniketsh.me@gmail.com"
#define FIREBASE_USER_PASS     "aniketsh.me@gmail.com"
#define FIREBASE_FUNCTION_URL  "https://us-central1-minii-network.cloudfunctions.net/getAllAnimations"


namespace minii_connect {
    void ProcessAuth();

    // --- Firebase objects ---
    inline firebase_ns::FirebaseApp app;
    inline WiFiClientSecure ssl_client;
    using AsyncClient = AsyncClientClass;
    inline AsyncClient aClient(ssl_client);
    inline UserAuth user_auth(FIREBASE_API_KEY, FIREBASE_USER_EMAIL, FIREBASE_USER_PASS);





    namespace device_state {

        inline bool is_connected_to_wifi() {
            return WiFi.status() == WL_CONNECTED;
        }
        inline bool is_authenticated() {
            return is_connected_to_wifi() && app.isAuthenticated();
        };

        inline bool data_pulled = false;
    };

    inline void start_serial() {
        Serial.begin(115200);
    }
    inline void init_wifi() {
        WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
        while (WiFi.status() != WL_CONNECTED) {
            delay(500);
            Serial.print(".");
        }
        Serial.println("");
        Serial.println("WiFi connected");
        Serial.println("IP address: ");
        Serial.println(WiFi.localIP());
        ssl_client.setInsecure();
    }

    inline void ProcessAuth(AsyncResult &aResult) {
        if (!aResult.isResult())
            return;

        if (aResult.isEvent()) {
            Firebase.printf("Event task: %s, msg: %s, code: %d\n", aResult.uid().c_str(),
                            aResult.eventLog().message().c_str(), aResult.eventLog().code());
            if (aResult.eventLog().code() == 10) {
                Serial.println("Authentication successful");
            }
        }
        if (aResult.isDebug())
            Firebase.printf("Debug task: %s, msg: %s\n", aResult.uid().c_str(), aResult.debug().c_str());

        if (aResult.isError())
            Firebase.printf("Error task: %s, msg: %s, code: %d\n", aResult.uid().c_str(),
                            aResult.error().message().c_str(),
                            aResult.error().code());

        if (aResult.available()) {
            // Log the task and payload
            Firebase.printf("task: %s, payload: %s\n", aResult.uid().c_str(), aResult.c_str());
        }
    }

    inline void init_firebase() {
        initializeApp(aClient, app, getAuth(user_auth), ProcessAuth, "authTask");
    }

    inline String retrieve_animations() {
        if (!app.ready()) return "null";

        // Get current ID token
        String idToken = app.getToken().c_str();
        Serial.println("🔐 ID Token retrieved");

        // Setup HTTPS client

        HTTPClient https;
        https.begin(ssl_client, FIREBASE_FUNCTION_URL);
        https.addHeader("Content-Type", "application/json");
        https.addHeader("Authorization", "Bearer " + idToken);

        // Cloud Function expects { "data": {} }
        String body = "{\"data\":{}}";

        int httpCode = https.POST(body);
        if (httpCode > 0) {
            Serial.printf("📡 Called Cloud Function: HTTP %d\n", httpCode);
            String payload = https.getString();
            https.end();
            return payload;
        } else {
            Serial.printf("❌ Function call failed: %s\n", HTTPClient::errorToString(httpCode).c_str());
            https.end();
            return "null";
        }
    }
}


class record_runtime {
    public:
    unsigned long start;
    String m_name;
        explicit record_runtime(String name):m_name(std::move(name)) {
            start = millis();
        }
        void reset() {
            start = millis();
        }
        [[nodiscard]] unsigned long get_time() const {
            return millis() - start;
        }
    ~record_runtime() {
            Serial.println(m_name + " took: " + String(get_time()) + "ms");
        }
};

#endif //MINII_CONNECT_H
