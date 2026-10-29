#include <raylib.h>

#include "./declarations/bricks.hpp"
#include "./declarations/ball.hpp"
#include "./declarations/player.hpp"


int main() 
{

    char* current_window = "start";

    Color playButtonColor = DARKGRAY;
    Color aboutButtonColor = DARKGRAY;
    Color backButtonColor = DARKPURPLE;
    Color playAgainButtonColor = DARKGRAY;

    Rectangle playButton = {575, 200, 300, 120};
    Rectangle aboutButton = {575, 400, 300, 120};
    Rectangle backButton = {20, 20, 300, 80};
    Rectangle playAgainButton = {515, 400, 450, 120};

    // the bricks will be 13 columns X 4 rows
    // each brick will be 4 spaces in width (13 * 4 = 52)
    // each brick will be 4 spaces in height (4 * 4 = 16) (20 spaces left for the ball & player)
    
    int screenWidth = 1500;
    int screenHeight = 900;

    Color black = {0, 0, 0, 255};
    Color grey = {44, 42, 43, 255};
    
    
    InitWindow(screenWidth, screenHeight, "Breakout");
    SetTargetFPS(60);

    Bricks bricks;
    Ball ball;
    Player player;

    
    while (!WindowShouldClose()) {
        
        BeginDrawing();


         if(current_window == "start") {
            ClearBackground(LIGHTGRAY);

            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                if(CheckCollisionPointRec(GetMousePosition(), playButton)) {
                    current_window = "game";

                }

                if(CheckCollisionPointRec(GetMousePosition(), aboutButton)) {
                    current_window = "about";
                }
            }
            
            if(CheckCollisionPointRec(GetMousePosition(), playButton)) {
                playButtonColor = GRAY;
            }
            else {
                playButtonColor = DARKGRAY;
            }

            

            if(CheckCollisionPointRec(GetMousePosition(), aboutButton)) {
                aboutButtonColor = GRAY;
            }
            else {
                aboutButtonColor = DARKGRAY;
            }

            DrawRectangleRounded(playButton, 1, 0, playButtonColor);
            DrawText("PLAY", 670, 245, 40, BLACK);

            DrawRectangleRounded(aboutButton, 1, 0, aboutButtonColor);
            DrawText("ABOUT", 660, 445, 40, BLACK);

            DrawText("Breakout", 595, 50, 60, BLACK);


        }


        if(current_window == "about") {

            ClearBackground(LIGHTGRAY);
            
                if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){

                if(CheckCollisionPointRec(GetMousePosition(), backButton)) {
                    current_window = "start";

                }

            }

            if(CheckCollisionPointRec(GetMousePosition(), backButton)) {
                backButtonColor = PURPLE;
            }
            else {
                backButtonColor = DARKPURPLE;
            }

            DrawText("Created By Mohamed Dahir.", 550, 400, 30, BLACK);
            DrawText("© MMXXVI", 675, 450, 30, BLACK);

            DrawRectangleRounded(backButton, 1, 0, backButtonColor);
            DrawText("BACK", 115, 45, 40, BLACK);

        }


        if(current_window == "game") {


            ClearBackground(black);
            
            DrawRectangleV({0,0}, {200, GetScreenHeight()}, grey);

            DrawText("LEVEL", 35, 30, 40, WHITE);
            DrawText(TextFormat("%i", player.level), 83, 100, 40, WHITE);

            DrawText("SCORE", 30, 375, 40, WHITE);
            DrawText(TextFormat("%i", player.score), 83, 445, 40, WHITE);

            DrawText("LIVES", 35, 700, 40, WHITE);
            DrawText(TextFormat("%i", player.lives), 83, 770, 40, WHITE);

            ball.calculateChanges();
            player.calculateChanges();
            bricks.calculateChanges();

            if(CheckCollisionCircleRec(ball.position, ball.radius, player.getRectangle())) {

                ball.yAxisOffset *= -1;

                if( (ball.position.x < player.getXAxisMidpoint() && ball.xAxisOffset > 0) ||
                    (ball.position.x > player.getXAxisMidpoint() && ball.xAxisOffset < 0)
                ) {
                    ball.xAxisOffset *= -1;
                }

            }


            for(int i = 0; i < 4; i++){

                for(int j = 0; j < 13; j++) {

                    if(!bricks.bricksVector[i][j].hasBeenHit) {

                        if(CheckCollisionCircleRec(ball.position, ball.radius, bricks.bricksVector[i][j].getRectangle())) {

                            // -------------------------------------------------------------------------------

                            // ball is moving upwards
                            if(ball.yAxisOffset < 0) {

                                // ball hits bottom of rectangle
                                if( ball.position.y - ball.radius < bricks.bricksVector[i][j].bottomSideOfOuterRectangle 
                                
                                ) {
                                    ball.yAxisOffset *= -1;
                                }

                                // ball hits left or right side of rectangle
                                if(
                                    (ball.position.x + ball.radius > bricks.bricksVector[i][j].leftSideOfOuterRectangle &&
                                    ball.position.y + ball.radius < bricks.bricksVector[i][j].bottomSideOfOuterRectangle
                                    ) ||
                                    (ball.position.x - ball.radius < bricks.bricksVector[i][j].rightSideOfOuterRectangle &&
                                     ball.position.y + ball.radius < bricks.bricksVector[i][j].bottomSideOfOuterRectangle)    
                                ) {
                                    ball.xAxisOffset *= -1;
                                }

                            }

                            else{


                            // ball is moving downards
                            // if(ball.yAxisOffset > 0) {

                                // ball hits top of rectangle
                                if(ball.position.y + ball.radius > bricks.bricksVector[i][j].topSideOfOuterRectangle &&
                                    ball.position.y + ball.radius < bricks.bricksVector[i][j].topSideOfOuterRectangle + 5
                                ) {
                                    ball.yAxisOffset *= -1;
                                }


                                // ball hits left or right side of the rectangle
                                if( (ball.position.x + ball.radius > bricks.bricksVector[i][j].leftSideOfOuterRectangle &&
                                    ball.position.y + ball.radius > bricks.bricksVector[i][j].topSideOfOuterRectangle
                                ) ||
                                    (ball.position.x - ball.radius < bricks.bricksVector[i][j].rightSideOfOuterRectangle &&
                                     ball.position.y + ball.radius > bricks.bricksVector[i][j].topSideOfOuterRectangle   
                                    )
                                ) {
                                    ball.xAxisOffset *= -1;
                                }

                            }

                         


                            player.score++;
                            bricks.bricksVector[i][j].hasBeenHit = true;
                        }
                    }
                }

            }

            if(ball.position.y + ball.radius >= GetScreenHeight()) {

                player.lives -= 1;
                ball.resetPosition();
            }

            if(bricks.newLevel) {
                player.level += 1;
                ball.resetPosition();
                bricks.clearBricks();
                bricks.addBricks();
            }

            if(player.lives == 0) {
                ball.resetPosition();
                bricks.clearBricks();
                bricks.addBricks();

                player.lives = 5;
                player.level = 1;
                player.score = 0;

                current_window = "game_over";
            }


            bricks.render();
            ball.render();
            player.render();
        
        
        }


        if(current_window == "game_over") {

            ClearBackground(LIGHTGRAY);

            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){


                if(CheckCollisionPointRec(GetMousePosition(), playAgainButton)) {
                    current_window = "game";
                }

            }
            
                        
            if(CheckCollisionPointRec(GetMousePosition(), playAgainButton)) {
                playAgainButtonColor = GRAY;
            }
            else {
                playAgainButtonColor = DARKGRAY;
            }


            DrawText("Game Over", 550, 245, 75, BLACK);

            DrawRectangleRounded(playAgainButton, 1, 0, playAgainButtonColor);
            DrawText("PLAY AGAIN", 620, 445, 40, BLACK);

        }
           


        EndDrawing();

    }
    
    CloseWindow();
}