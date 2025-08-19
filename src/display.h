//
// Created by aniket on 7/30/25.
//

#ifndef DISPLAY_H
#define DISPLAY_H
#include "MD_Parola.h"
#include "types.h"

#define HARDWARE_TYPE MD_MAX72XX::PAROLA_HW
#define MAX_DEVICES 1
#define CS_PIN    D8

namespace minii_connect {

    class Display {
    public:
        MD_MAX72XX matrix;

        Display( uint8_t intensity = 5)
            : matrix(HARDWARE_TYPE, CS_PIN, MAX_DEVICES)
        {
            matrix.begin();
            matrix.control(MD_MAX72XX::INTENSITY, intensity);
            matrix.clear();
        }

        void drawFrame(const frame_t &frame) {
            matrix.clear();

            for (int y = 0; y < frame.size(); y++) {
                for (int x = 0; x < frame[y].size(); x++) {
                    matrix.setPoint(y, x, frame[y][x]);  // row, column
                }
            }

            matrix.update();  // push to display
        }
    };

}
#endif //DISPLAY_H
