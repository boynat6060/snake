#include <string>
#include <iostream>
#include <deque>
#include <vector>
#include "raylib.h"
#include <ctime>
#include <cstdlib>

//declare all possible game screens
typedef enum gameScreen {LOGO, TITLE, GAME, OVER, WIN} gameScreen;

//define Width, Height, and how big a grid cell should be
const int screenWidth = 500;
const int screenHeight = 500;
int cell = 50;
int padding = static_cast<int> (cell * 0.06f + 0.5f);//makes the game scalable by converting to int (no weird pixel alignment)
int miniCell = cell - (2 * padding);//how big snake segment should be

//Centers Text
void centerTextX(const char* text, int y, int fontSize, Color color) {
    int xCord = (screenWidth - MeasureText(text, fontSize)) / 2;
    DrawText(text, xCord, y, fontSize, color);
}

//creates the grid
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

//define what a point is
struct point {
    int x;
    int y;
};

//holds everything the snake could ever need
class snake {
    public:
        std::deque<point> snakeBody = {{4, 4}, {5, 4}, {6, 4}, {7, 4}, {8, 4}};//deque to hold every snake segment
        enum direction {left, right, up, down} direction;//defines how movement direction is tracked
        Color snakeColor = GOLD;//snake's color
        bool gameOver = 0;//tracks when the game should end
        int finalLength;//when game ends, this is used to show final score

        //runs when a snake object is created
        snake() {
            direction = left;//when a snake is made, it is set to go Left
        }

        //draws the snake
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

        //runs on every move tick, determines where segments should go and how to grow
        void processMove(bool grow) {
            point tempHead;//used to add the next point
            switch (direction) {//how to move for every direction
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
            snakeBody.push_front(tempHead);//makes the new point the snakes head

            if (!grow) {
                snakeBody.pop_back();//if we shouldnt grow, delete the tail point
            }
        }

        //detects walls
        void detectWall() {
            point head = snakeBody.at(0);
            if ((head.x < 0 || head.x > 9) || (head.y < 0 || head.y > 9)) {
                gameOver = 1;//if the head is ever out of bounds, game over
            }
        }

        //detects crashes
        void detectCrash() {
            point head;
            head.x = snakeBody.at(0).x;
            head.y = snakeBody.at(0).y;
            for (int i = 1; i < snakeBody.size(); i++) {
                int tempx = snakeBody.at(i).x;
                int tempy = snakeBody.at(i).y;

                if (head.x == tempx && head.y == tempy) {
                    gameOver = 1;//if the head and another segment are ever in the same place, game over
                    break;
                }
            }
        }

        //resets the snake for a new game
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

//everything an apple could ever hope for
class apple {
    public:
        point currentPoint;//will be the apple's location

        //makes a point, and if it works, keeps it
        void generatePoint(const std::deque<point>& body) {
            point tempPoint;

            do {
                tempPoint = {rand() % 10, rand() % 10};//random x and y between 0 and 9
            } while (!isValidPoint(tempPoint, body));//repeat until the point is valid

            currentPoint = tempPoint;
        }

        //checks if the point is valud
        bool isValidPoint(point tempPoint, const std::deque<point>& body) {
            for (int i = 0; i < body.size(); i++) {
                if (tempPoint.x == body.at(i).x && tempPoint.y == body.at(i).y) {
                    return false;//if the point overlaps with the snake, its not valid
                }
            }
            return true;//otherwise we ball
        }

        //draws the apple
        void drawApple(point applePoint) {
            DrawRectangle(applePoint.x * cell + padding, applePoint.y * cell + padding, miniCell, miniCell, RED);
        }

};

int main() {
    std::cout << "main() running." << std::endl;//to check if main was reached

    srand(time(0));//set random seed

    snake Snake;//make snake
    apple Apple;//make apple
    Apple.generatePoint(Snake.snakeBody);//start making points

    InitWindow(screenWidth, screenHeight, "Snake");//open the game window

    gameScreen screen = LOGO;//first screen
    
    int fps = 60;
    float delaySec = 1.5;
    int frameCount = 0;
    int gameResult = -1;
    bool gamePaused = false;
    bool shouldClose = false;

    SetTargetFPS(fps);

    //game loop
    while (!WindowShouldClose() && !shouldClose) {
        if (IsKeyPressed(KEY_Q)) {
            shouldClose = true;//close if Q is pressed
        }

        //game logic
        switch (screen) {
            case LOGO:
            {
                frameCount++;
                //shows logo for delaySec seconds
                if (frameCount > fps * delaySec) {
                    screen = TITLE;
                    frameCount = 0;
                }
            } break;
            case TITLE:
            {
                frameCount++;

                //start the game
                if (IsKeyPressed(KEY_ENTER)) {
                    screen = GAME;
                }
            } break;
            case GAME:
            {
                frameCount++;
                bool moveTick = (frameCount % 20 == 0);//how often we move
                bool shouldGrow = false;//shouldnt grow unless we eat an apple
                bool moveLock = 0;//will be used to prevent double inputs

                //triggers a growth if an apple is eaten
                if (moveTick) {
                    shouldGrow = (Snake.snakeBody.front().x == Apple.currentPoint.x && Snake.snakeBody.front().y == Apple.currentPoint.y);
                    if (shouldGrow) {
                        Apple.generatePoint(Snake.snakeBody);
                    }
                    Snake.processMove(shouldGrow);//if its time to move, move
                    moveLock = false;//reset the lock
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
                    Snake.finalLength = Snake.snakeBody.size();//set our score
                    gameResult = 0;//game over
                }

                if (Snake.snakeBody.size() >= 100) {
                    gameResult = 1;//win!
                }

                if (gameResult == 1) {
                    screen = WIN;//win!
                }

                if (gameResult == 0) {
                    screen = OVER;//lose :(
                }

            } break;
            case OVER:
            {
                //new game!
                if (IsKeyPressed(KEY_ENTER)) {
                    screen = TITLE;
                    Snake.reset();
                    gameResult = -1;
                }
                //exit
                if (IsKeyPressed(KEY_E)) {
                    shouldClose = true;
                }
            } break;
            case WIN: 
            {
                //new game!
                if (IsKeyPressed(KEY_ENTER)) {
                    screen = TITLE;
                    Snake.reset();
                }
                //exit
                if (IsKeyPressed(KEY_E)) {
                    shouldClose = true;
                }
            } break;
            default: break;
        }

        BeginDrawing();//all drawing should be done here
        {
            switch (screen) {
                case LOGO:
                {
                    DrawText("NCB", (screenWidth - MeasureText("NCB", 30)) / 2, 100, 30, DARKGRAY);//logo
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
                    Apple.drawApple(Apple.currentPoint);//draw apple
                    Snake.drawSnake();//draw snake
                } break;
                case OVER:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, DARKGRAY);
                    centerTextX("Game Over", 200, 50, RED);
                    centerTextX(TextFormat("Score: %d", Snake.finalLength), 300, 35, RED);//displays score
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
                    );//wining background
                    centerTextX("You Win!!!", 200, 50, GREEN);
                    centerTextX("Press ENTER to play again or E to exit.", 400, 20, DARKGREEN);
                }
                default: break;
            }
        }
        EndDrawing();//drawing should be done before here
    }

    CloseWindow();//close the game when the loop ends

    return 0;//finish!
}