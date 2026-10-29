#pragma once

#include <raylib.h>

class Ball {

    public:
        Vector2 position = {865, 460};
        int radius = 12;
        int xAxisOffset = -6;
        int yAxisOffset = 6;
        Color color = {255, 255, 255, 255};
        void calculateChanges();
        void render();
        void resetPosition();

};