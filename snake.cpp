#include <string>
#include <iostream>
#include <deque>
#include <vector>
#include "raylib.h"

typedef enum gameScreen {LOGO, TITLE, GAME, OVER, WIN} gameScreen;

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
        std::deque<point> snakeBody = {{4, 4}, {5, 4}, {6, 4}, {7, 4}, {8, 4}};
        enum direction {left, right, up, down} direction;
        int padding = static_cast<int> (cell * 0.06f + 0.5f);
        int miniCell = cell - (2 * padding);
        Color snakeColor = GOLD;
        bool gameOver = 0;

        snake() {
            direction = left;
        }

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

        void processMove() {
            point tempHead;
            switch (direction) {
                case left: {
                    tempHead.x = snakeBody.at(0).x - 1;
                    tempHead.y = snakeBody.at(0).y;
                    break;
                }
                case right: {
                    tempHead.x = snakeBody.at(0).x + 1;
                    tempHead.y = snakeBody.at(0).y;
                    break;
                }
                case up: {
                    tempHead.x = snakeBody.at(0).x;
                    tempHead.y = snakeBody.at(0).y - 1;
                    break;
                }
                case down: {
                    tempHead.x = snakeBody.at(0).x;
                    tempHead.y = snakeBody.at(0).y + 1;
                    break;
                }
                default: break;
            }
            snakeBody.push_front(tempHead);
            snakeBody.pop_back();
        }

        void detectWall() {
            point head = snakeBody.at(0);
            if ((head.x < 0 || head.x > 9) || (head.y < 0 || head.y > 9)) {
                gameOver = 1;
            }
        }

        void detectCrash() {
            point head;
            head.x = snakeBody.at(0).x;
            head.y = snakeBody.at(0).y;
            for (int i = 1; i < snakeBody.size(); i++) {
                int tempx = snakeBody.at(i).x;
                int tempy = snakeBody.at(i).y;

                if (head.x == tempx && head.y == tempy) {
                    gameOver = 1;
                    break;
                }
            }
        }

        void reset() {
            int length = snakeBody.size();
            for (int i = 0; i < length; i++) {
                snakeBody.pop_back();
            }
            int x = 4;
            while (x < 9) {
                snakeBody.push_back({x, 4});
                x++;
            }
            gameOver = 0;
            direction = left;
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

        //game logic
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

                if (IsKeyPressed(KEY_W)) {
                    screen = WIN;
                }
                
                frameCount++;
                bool moveTick = (frameCount % 20 == 0);
                bool moveLock;
                if (moveTick) {
                    Snake.processMove();
                    moveLock = false;
                }

                //store direction for movement processing
                if (IsKeyPressed(KEY_LEFT) && Snake.direction != snake::right && !moveLock) {
                    Snake.direction = snake::left;
                    moveLock = true;
                } 
                if (IsKeyPressed(KEY_RIGHT) && Snake.direction != snake::left && !moveLock) {
                    Snake.direction = snake::right;
                    moveLock = true;
                }
                if (IsKeyPressed(KEY_DOWN) && Snake.direction != snake::up && !moveLock) {
                    Snake.direction = snake::down;
                    moveLock = true;
                }
                if (IsKeyPressed(KEY_UP) && Snake.direction != snake::down && !moveLock) {
                    Snake.direction = snake::up;
                    moveLock = true;
                }

                Snake.detectWall();
                Snake.detectCrash();

                if (Snake.gameOver) {
                    gameResult = 0;
                }

                if (Snake.snakeBody.size() >= 100) {
                    gameResult = 1;
                }

                if (gameResult == 1) {
                    screen = WIN;
                }

                if (gameResult == 0) {
                    screen = OVER;
                }

            } break;
            case OVER:
            {
                if (IsKeyPressed(KEY_ENTER)) {
                    screen = TITLE;
                    Snake.reset();
                    gameResult = -1;
                }
                if (IsKeyPressed(KEY_E)) {
                    shouldClose = true;
                }
            } break;
            case WIN: 
            {
                if (IsKeyPressed(KEY_ENTER)) {
                    screen = TITLE;
                    Snake.reset();
                }
                if (IsKeyPressed(KEY_E)) {
                    shouldClose = true;
                }
            } break;
            default: break;
        }

        BeginDrawing();
        {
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
                    centerTextX("Press ENTER to play again or E to exit.", 400, 20, RED);
                } break;
                case WIN:
                {
                    DrawRectangle(
                        0,
                        0,
                        screenWidth, 
                        screenHeight,
                        DARKGRAY
                    );
                    centerTextX("You Win!!!", 200, 50, GREEN);
                    centerTextX("Press ENTER to play again or E to exit.", 400, 20, DARKGREEN);
                }
                default: break;
            }
        }
        EndDrawing();
    }

    CloseWindow();

    return 0;
}