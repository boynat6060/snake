#include <iostream>
#include <string>
#include "raylib.h"
using namespace std;

typedef enum GameScreen {LOGO, TITLE, GAMEPLAY, ENDING} GameScreen;  //different screens for the game

void ending(int w, int h);

int main() {
    cout << "main() has be called." << endl;

    const int screenWidth = 500;
    const int screenHeight = 500;

    //initalize the window
    InitWindow(screenWidth, screenHeight, "Test Window");

    GameScreen screen = LOGO;

    int logoDelaySeconds = 2;
    int framesCounter = 0;
    int gameResult = -1; // 0 = lose, 1 = win, -1 = undef.
    bool gamePaused = false;

    SetTargetFPS(60);

    //game loop
    while (!WindowShouldClose()) {
        //set when the screen should change
        switch (screen) {
            case LOGO:
            {
                framesCounter++;

                if (framesCounter > 60 * logoDelaySeconds) {
                    screen = TITLE;
                    framesCounter = 0;
                }
                
            } break;
            case TITLE:
            {
                framesCounter++;

                if (IsKeyPressed(KEY_ENTER)) {
                    screen = GAMEPLAY;
                }
            } break;
            case GAMEPLAY:
            {
                if (!gamePaused) {
                    //gameplay
                }
                
                if (IsKeyPressed(KEY_ENTER)) {
                    screen = ENDING;
                }
            } break;
            case ENDING:
            {
                framesCounter++;

                if (IsKeyPressed(KEY_ENTER)) {
                    screen = TITLE;
                }
            } break;
            default: break;
        }

        //draw the screen
        BeginDrawing();

        //set bg
        ClearBackground(RAYWHITE);

            //sets up each screen
            switch (screen) {
                case LOGO:
                    {
                        DrawText("Hello World!", 20, 20, 40, LIGHTGRAY);
                        //           TEXT        X   Y  SIZE   COLOR
                    } break;

                case TITLE:
                    {
                        DrawRectangle(0, 0, screenWidth, screenHeight, DARKPURPLE);
                        //            X  Y     WIDTH       HEIGHT       COLOR
                        DrawText("Welcome to the game.", 20, 20, 30, BLUE);
                        //              TEXT             X   Y  SIZE COLOR
                        DrawText("Press ENTER to start.", 120, 230, 20, GREEN);
                        //              TEXT               X    Y  SIZE COLOR
                    } break;

                case GAMEPLAY:
                    {
                        DrawRectangle(0, 0, screenWidth, screenHeight, DARKPURPLE);
                        //            X  Y     WIDTH        HEIGHT      COLOR
                        DrawText("Press ENTER to advance.", 20, 20, 30, BLUE);
                        //              TEXT                X   Y  SIZE COLOR
                    } break;
                
                case ENDING:
                    {
                        ending(screenWidth, screenHeight);
                    } break;
                
                default: break;
            }

            //stops drawing
            EndDrawing();
    }

    //de-initalize
    CloseWindow();

    return 0;
}

void ending(int w, int h) {
    DrawRectangle(0, 0, w, h, DARKPURPLE);
    //            X  Y      WIDTH      HEIGHT       COLOR
    DrawText("Game Over", 20, 20, 50, RED);
    //           TEXT     X   Y  SIZE COLOR
    DrawText("Press ENTER to start over.", 20, 100, 25, LIGHTGRAY);
    //              TEXT                    X    Y SIZE  COLOR
}