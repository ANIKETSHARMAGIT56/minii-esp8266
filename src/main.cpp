
#include <Arduino.h>
#include "dataparser.h"
#include "minii-connect.h"
#include <Ticker.h>

#include "display.h"

// --- Setup ---
std::vector<animation_data> animations;
int frame_interval;
void setup() {

    minii_connect::start_serial();
    while (!Serial) {
    } {
        record_runtime _("init wifi");
        minii_connect::init_wifi();
    } {
        //initialize firebase
        record_runtime _("init firebase");
        minii_connect::init_firebase();
    }
    //authenticate
    {
        record_runtime _("auth");
        while (!minii_connect::app.isAuthenticated()) {
            minii_connect::app.loop();
        }
    }

    String jsonString; {
        //retrieve data
        record_runtime _("retrieve animations");
        jsonString = minii_connect::retrieve_animations();
    }

    minii_connect::device_state::data_pulled = true;
    dataparser::parseAnimations(jsonString,animations);
    dataparser::printGlobal(animations);
    frame_interval=animations[0].frame_interval;
}
minii_connect::Display D(5);
int currentframe=0;
int lasttime=0;

// --- Main Loop ---
void loop() {
    if (millis()-lasttime>=frame_interval) {
        if (currentframe==animations[0].animation_frames.size()) currentframe=0;
        D.drawFrame(animations[0].animation_frames[currentframe]);
        currentframe++;
        lasttime=millis();
    }
}
