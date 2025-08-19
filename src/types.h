//
// Created by aniket on 7/29/25.
//

#ifndef TYPES_H
#define TYPES_H
#include <array>
#include <vector>
#include <Arduino.h>

typedef std::array<std::array<int, 8>,8 > frame_t;
typedef std::vector<frame_t> frames_t;

struct animation_data {
    String name;
    String senderName;
    String senderEmail;
    frames_t animation_frames;
    int frame_interval;
};

typedef std::vector<animation_data> animations_t;
inline animations_t global_animations;

namespace minii_connect {
    enum error_code {
        JSON_PARSE_ERROR = 1,
        OK = 0
    };
}

#endif //TYPES_H
