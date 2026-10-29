#pragma once

#include <raylib.h>

class Racket {

    public:
        Vector2 position = {350, 860};
        int width = 175;
        int height = 30;
        void calculateChanges();
        void render();
        Rectangle getRectangle();
        Color color = {255, 255, 255, 255};
        int xAxisOffset = 10;
        int getXAxisMidpoint();


};