//
// Created by aniket on 7/29/25.
//

#ifndef DATAPARSER_H
#define DATAPARSER_H
#include "types.h"
#include <ArduinoJson.h>

namespace dataparser {
    inline minii_connect::error_code parseAnimations(const String& jsonString, std::vector<animation_data>& animations) {
        JsonDocument doc; // Adjust size if needed
        DeserializationError error = deserializeJson(doc, jsonString);
        if (error) {
            Serial.print(F("deserializeJson() failed: "));
            Serial.println(error.f_str());
            return minii_connect::JSON_PARSE_ERROR;
        }

        const JsonObject result = doc["result"];

        // ----------- Helper Lambda to Parse Animation -----------
        auto parseAnimation = [&animations](const JsonObject animObj, const String& senderName, const String& senderEmail) {
            animation_data anim;
            anim.name = animObj["name"].as<String>();
            anim.senderName = senderName;
            anim.senderEmail = senderEmail;
            anim.frame_interval = animObj["frameDuration"].as<int>();

            const JsonArray frames = animObj["frames"];
            for (JsonArray frame : frames) {
                frame_t f{};
                for (int i = 0; i < 8; i++) {
                    JsonArray row = frame[i];
                    for (int j = 0; j < 8; j++) {
                        f[i][j] = row[j].as<int>();
                    }
                }
                anim.animation_frames.push_back(f);
            }
            animations.push_back(anim);
        };

        // ----------- Personal Animation -----------
        if (result.containsKey("personal")) {
            JsonObject personal = result["personal"];
            parseAnimation(personal, "", "");
        }

        // ----------- Friend Animations -----------
        if (result.containsKey("friends")) {
            JsonObject friends = result["friends"];
            for (JsonPair kv : friends) {
                JsonObject friendAnim = kv.value();
                String senderName = friendAnim["senderName"] | "";
                String senderEmail = friendAnim["senderEmail"] | "";
                parseAnimation(friendAnim, senderName, senderEmail);
            }
        }
        return minii_connect::error_code::OK;
    }

    inline void printGlobal(std::vector<animation_data>& animations) {
        Serial.println("== Global Animations ==");

        for (size_t idx = 0; idx < animations.size(); ++idx) {
            const animation_data& anim = animations[idx];

            Serial.print("Animation ");
            Serial.println(idx + 1);

            Serial.print("  Name: ");
            Serial.println(anim.name);

            Serial.print("  Sender: ");
            Serial.println(anim.senderName);

            Serial.print("  Email: ");
            Serial.println(anim.senderEmail);

            Serial.print("  Frame Interval: ");
            Serial.print(anim.frame_interval);
            Serial.println(" ms");

            Serial.print("  Total Frames: ");
            Serial.println(anim.animation_frames.size());

            for (size_t f = 0; f < anim.animation_frames.size(); ++f) {
                Serial.print("    Frame ");
                Serial.println(f + 1);
                for (int i = 0; i < 8; ++i) {
                    Serial.print("      ");
                    for (int j = 0; j < 8; ++j) {
                        Serial.print(anim.animation_frames[f][i][j]);
                        Serial.print(" ");
                    }
                    Serial.println();
                }
            }

            Serial.println();
        }
    }

}


#endif //DATAPARSER_H
