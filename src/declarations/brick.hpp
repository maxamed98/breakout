#pragma once

#include <raylib.h>

class Brick {

    public:
        Vector2 position;
        int cellSize = 25;
        int width = 4 * cellSize; 
        int height = 4 * cellSize;
        int xAxisOffset = 200;
        Color color;
        Rectangle rectangle;
        bool hasBeenHit = false;
        Rectangle getRectangle();

        // The outer rectangle is a new rectangle that contains the orginal
        // it will be used for determining the new direction of the ball after a collision
        
        int leftSideOfOuterRectangle;
        int rightSideOfOuterRectangle;
        int topSideOfOuterRectangle;
        int bottomSideOfOuterRectangle;

};