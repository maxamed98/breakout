#include "../declarations/ball.hpp"


void Ball::calculateChanges() {

    position.x += xAxisOffset;
    position.y += yAxisOffset;

    if(position.y - radius <= 0) {
        yAxisOffset *= -1;
    }

    if(position.x - radius <= 200 || position.x + radius  >= GetScreenWidth()) {
        xAxisOffset *= -1;
    }

}



void Ball::render() {

    DrawCircleV(
                    position,
                    radius,
                    color
                );


}


void Ball::resetPosition() {

    position = {850, 450};

    int leftOrRight[2] = {-6, 6};
    int randomNum = GetRandomValue(0, 1);

    xAxisOffset = leftOrRight[randomNum];

    yAxisOffset = 6;
    calculateChanges();

}