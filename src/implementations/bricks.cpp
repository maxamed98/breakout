#include "../declarations/bricks.hpp"

Bricks::Bricks() {

    addBricks();

}


void Bricks::addBricks() {

    newLevel = false;


    for(int i = 0; i < 4; i++){

        for(int j = 0; j < 13; j++){

            brick.position.x = brick.xAxisOffset + (xAxisPosition[j] * brick.cellSize) ;
            brick.position.y = yAxisPosition[i] * brick.cellSize;

            switch(i) {
                case 0:
                    brick.color = colors1[j];
                    break;

                case 1:
                    brick.color = colors2[j];
                    break;

                case 2:
                    brick.color = colors3[j];
                    break;

                case 3:
                    brick.color = colors4[j];
                    break;
            }


            // I've accounted for 3px offset from the actual edge of each side of the rectangle
            // This means the outer rectangle contains the rectangle actually being renders
            // this makes it easier to calculate the physics of the ball after collision

            brick.leftSideOfOuterRectangle = brick.position.x - 3;
            brick.rightSideOfOuterRectangle = brick.position.x + brick.width + 3;
            brick.topSideOfOuterRectangle = brick.position.y - 3;
            brick.bottomSideOfOuterRectangle = brick.position.y + brick.height + 3;

            brick.rectangle = {brick.position.x, brick.position.y, brick.width, brick.height};

            brick.hasBeenHit = false;

            bricksVector[i].push_back(brick);

        }


    }


}


void Bricks::render() {


    for(int i = 0; i < 4; i++) {

        for(int j = 0; j < 13; j++) {

            if(!bricksVector[i][j].hasBeenHit) {

                DrawRectangleRec(
                                    bricksVector[i][j].getRectangle(),
                                    bricksVector[i][j].color
                                );

            }

        }

    }



}



void Bricks::clearBricks() {

    for(int i = 0; i < 4; i++) {

        bricksVector[i].clear();

    }

}


void Bricks::calculateChanges() {

    int counter = 0;

    for(int i = 0; i < 4; i++) {

        for(int j = 0; j < 13; j++) {

            if(bricksVector[i][j].hasBeenHit == true) {
                counter++;
            }

        }

    }

    if(counter == 52) {
        newLevel = true;
    }


}