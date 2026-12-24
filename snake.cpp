#include <string>
#include <iostream>
#include <vector>
#include "raylib.h"

typedef enum gameScreen {LOGO, TITLE, GAME, OVER} gameScreen;

const int screenWidth = 500;
const int screenHeight = 500;
int cell = 50;

void centerTextX(const char* text, int y, int fontSize, Color color) {
    int xCord = (screenWidth - MeasureText(text, fontSize)) / 2;
    DrawText(text, xCord, y, fontSize, color);
}

void createGrid() {
    for (int row = 0; row < screenWidth / 50; row++) {
        for (int col = 0; col < screenHeight / 50; col++) {
            Color currentColor;
            Color numColor;
            if ((row + col) % 2 == 0) {
                currentColor = DARKGREEN;
                numColor = LIME;
            }
            else {
                currentColor = LIME;
                numColor = DARKGREEN;
            }
            DrawRectangle(col * cell, row * cell, cell, cell, currentColor);
            if (row == 0) {
                std::string colStr = std::to_string(col + 1);
                const char* colChr = colStr.c_str();
                DrawText(colChr, (col * cell) + 3, 3, 20, numColor);
            }
            if (col == 0) {
                std::string rowStr = std::to_string(row + 1);
                const char* rowChr = rowStr.c_str();
                DrawText(rowChr, 3, (row * cell) + 3, 20, numColor);
            }
        }
    }
}

struct point {
    int x;
    int y;
};

class snake {
    public:
        std::vector<point> snakeBody = {{4, 4}, {5, 4}, {6, 4}};
        char direction = 'L';
        int padding = static_cast<int> (cell * 0.06f + 0.5f);
        int miniCell = cell - (2 * padding);
        Color snakeColor = GOLD;

        void drawSnake() {
            for (int numSeg = 0; numSeg < snakeBody.size(); numSeg++) {
                //head
                if (numSeg == 0) {
                    DrawRectangle(
                        snakeBody.at(0).x * cell + padding,
                        snakeBody.at(0).y * cell + padding,
                        miniCell,
                        miniCell,
                        ORANGE
                    );
                    continue;
                }
                //body
                DrawRectangle(
                    snakeBody.at(numSeg).x * cell + padding,//x
                    snakeBody.at(numSeg).y * cell + padding,//y
                    miniCell,//xSize
                    miniCell,//ySize
                    snakeColor//color
                );

            }
        }
};

int main() {
    std::cout << "main() running." << std::endl;

    snake Snake;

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
                Snake.drawSnake();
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