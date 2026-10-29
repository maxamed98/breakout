#include "../declarations/racket.hpp"


void Racket::calculateChanges() {

    if(IsKeyDown(KEY_RIGHT)) {

        if(position.x + width + xAxisOffset >= GetScreenWidth()){
            position.x = position.x;
        }
        else{
            position.x += xAxisOffset;
        }

    }


    if(IsKeyDown(KEY_LEFT)) {

        if(position.x - xAxisOffset <= 200){
            position.x = position.x;
        }
        else{
            position.x -= xAxisOffset;
        }

    }

    


}



void Racket::render() {

    Rectangle rectangle = {position.x, position.y, width, height};


    DrawRectangleRounded(
                            rectangle,
                            0.8,
                            0,
                            color
                        );



}


Rectangle Racket::getRectangle() {

    Rectangle rectangle = {position.x, position.y, width, height};

    return rectangle;

}


int Racket::getXAxisMidpoint() {

    int midpoint = position.x + (0.5 * width);

    return midpoint;

}
