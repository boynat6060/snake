#include <string>
#include <iostream>
#include "raylib.h"

typedef enum gameScreen {LOGO, TITLE, GAME, OVER} gameScreen;

const int screenWidth = 500;
const int screenHeight = 500;

void centerTextX(const char* text, int y, int fontSize, Color color) {
    int xCord = (screenWidth - MeasureText(text, fontSize)) / 2;
    DrawText(text, xCord, y, fontSize, color);
}

void createGrid() {
    int cell = 50;
    for (int row = 0; row < screenWidth / 50; row++) {
        for (int col = 0; col < screenHeight / 50; col++) {
            Color currentColor;
            if ((row + col) % 2 == 0) {
                currentColor = DARKGREEN;
            }
            else {
                currentColor = DARKPURPLE;
            }
            DrawRectangle(row * cell, col * cell, cell, cell, currentColor);
        }
    }
}

int main() {
    std::cout << "main() running." << std::endl;

    InitWindow(screenWidth, screenHeight, "Snake");

    gameScreen screen = LOGO;
    
    int fps = 60;
    float delaySec = 1.5;
    int frameCount = 0;
    int gameResult = -1;
    bool gamePaused = false;
    bool shouldClose = false;

    SetTargetFPS(fps);

    while (!WindowShouldClose() && !shouldClose) {
        if (IsKeyPressed(KEY_Q)) {
            shouldClose = true;
        }

        switch (screen) {
            case LOGO:
            {
                frameCount++;
                if (frameCount > fps * delaySec) {
                    screen = TITLE;
                    frameCount = 0;
                }
            } break;
            case TITLE:
            {
                frameCount++;

                if (IsKeyPressed(KEY_ENTER)) {
                    screen = GAME;
                }
            } break;
            case GAME:
            {
                if (IsKeyPressed(KEY_ENTER)) {
                    screen = OVER;
                }
            } break;
            case OVER:
            {
                if (IsKeyPressed(KEY_ENTER)) {
                    screen = TITLE;
                }
                if (IsKeyPressed(KEY_E)) {
                    shouldClose = true;
                }
            } break;
            default: break;
        }

        BeginDrawing();

        switch (screen) {
            case LOGO:
            {
                DrawText("NCB", (screenWidth - MeasureText("NCB", 30)) / 2, 100, 30, DARKGRAY);
            } break;
            case TITLE:
            {
                DrawRectangle(0, 0, screenWidth, screenHeight, DARKPURPLE);
                centerTextX("Snake!", 40, 40, GREEN);
                centerTextX("Press ENTER to begin!", 140, 25, DARKGREEN);
            } break;
            case GAME:
            {
                DrawRectangle(0, 0, screenWidth, screenHeight, DARKPURPLE); //bg
                createGrid();
            } break;
            case OVER:
            {
                DrawRectangle(0, 0, screenWidth, screenHeight, DARKGRAY);
                centerTextX("Game Over", 200, 50, RED);
            } break;
            default: break;
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}