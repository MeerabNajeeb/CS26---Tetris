
// Roll number: BSCS26108

#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

Picture img;

const int ROWS = 20;
const int COLS = 10;
const int SIZE = 25;

int board[ROWS][COLS];
int piece[4][4];

int score = 0;
int level = 1; // BONUS: Level System

bool gameOver = false;
bool paused = false;

int pieceX, pieceY;
int pieceType;

double lastFall = 0;

// Seven Tetris shapes
int shapes[7][4][4] = {
    {
        {0,0,0,0},
        {1,1,1,1},
        {0,0,0,0},
        {0,0,0,0}
    },
    {
        {1,0,0,0},
        {1,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    {
        {0,0,1,0},
        {1,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    {
        {1,1,0,0},
        {1,1,0,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    {
        {0,1,1,0},
        {1,1,0,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    {
        {0,1,0,0},
        {1,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    {
        {1,1,0,0},
        {0,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    }
};

// Set pixel colour
void setPixel(int x, int y, int r, int g, int b) {
    if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
        img.pic[y][x][0] = r;
        img.pic[y][x][1] = g;
        img.pic[y][x][2] = b;
    }
}

// Draw rectangle
void drawRect(int x, int y, int w, int h,
              int r, int g, int b) {

    int i = 0;

    while (i < h) {
        int j = 0;

        while (j < w) {
            setPixel(x + j, y + i, r, g, b);
            j++;
        }

        i++;
    }
}

// Check if piece can move
bool canMove(int newX, int newY, int newPiece[4][4]) {

    int y = 0;

    while (y < 4) {
        int x = 0;

        while (x < 4) {

            if (newPiece[y][x] == 1) {

                int bx = newX + x;
                int by = newY + y;

                if (bx < 0 || bx >= COLS || by >= ROWS) {
                    return false;
                }

                if (by >= 0 && board[by][bx] != 0) {
                    return false;
                }
            }

            x++;
        }

        y++;
    }

    return true;
}

// Create new piece
void newPiece() {

    pieceType = rand() % 7;

    int y = 0;

    while (y < 4) {
        int x = 0;

        while (x < 4) {
            piece[y][x] = shapes[pieceType][y][x];
            x++;
        }

        y++;
    }

    pieceX = 3;
    pieceY = 0;

    if (!canMove(pieceX, pieceY, piece)) {
        gameOver = true;
    }
}

// Rotate piece
void rotatePiece() {

    int rotated[4][4];

    int y = 0;

    while (y < 4) {
        int x = 0;

        while (x < 4) {
            rotated[y][x] = piece[3 - x][y];
            x++;
        }

        y++;
    }

    if (canMove(pieceX, pieceY, rotated)) {

        y = 0;

        while (y < 4) {
            int x = 0;

            while (x < 4) {
                piece[y][x] = rotated[y][x];
                x++;
            }

            y++;
        }
    }
}

// Clear complete rows
void clearRows() {

    int y = ROWS - 1;
    int cleared = 0;

    while (y >= 0) {

        bool full = true;
        int x = 0;

        while (x < COLS) {
            if (board[y][x] == 0) {
                full = false;
            }

            x++;
        }

        if (full) {

            int row = y;

            while (row > 0) {

                x = 0;

                while (x < COLS) {
                    board[row][x] = board[row - 1][x];
                    x++;
                }

                row--;
            }

            x = 0;

            while (x < COLS) {
                board[0][x] = 0;
                x++;
            }

            cleared++;
        }
        else {
            y--;
        }
    }

    if (cleared == 1) score += 100;
    if (cleared == 2) score += 300;
    if (cleared == 3) score += 500;
    if (cleared == 4) score += 800;

    // BONUS: Update level after scoring
    level = score / 500 + 1;
}

// Place piece on board
void lockPiece() {

    int y = 0;

    while (y < 4) {
        int x = 0;

        while (x < 4) {

            if (piece[y][x] == 1) {

                int bx = pieceX + x;
                int by = pieceY + y;

                if (by >= 0 && by < ROWS &&
                    bx >= 0 && bx < COLS) {

                    board[by][bx] = pieceType + 1;
                }
            }

            x++;
        }

        y++;
    }

    clearRows();
    newPiece();
}

// Move piece down
void moveDown() {

    if (canMove(pieceX, pieceY + 1, piece)) {
        pieceY++;
    }
    else {
        lockPiece();
    }
}

// Reset game
void resetGame() {

    int y = 0;

    while (y < ROWS) {
        int x = 0;

        while (x < COLS) {
            board[y][x] = 0;
            x++;
        }

        y++;
    }

    score = 0;
    level = 1; // BONUS: Reset level

    gameOver = false;
    paused = false;

    newPiece();
    lastFall = get_time();
}

// Draw one score digit
void drawDigit(int x, int y, int digit) {

    int numbers[10][5] = {
        {7,5,5,5,7},
        {2,6,2,2,7},
        {7,1,7,4,7},
        {7,1,7,1,7},
        {5,5,7,1,1},
        {7,4,7,1,7},
        {7,4,7,5,7},
        {7,1,1,1,1},
        {7,5,7,5,7},
        {7,5,7,1,7}
    };

    int row = 0;

    while (row < 5) {

        int col = 0;

        while (col < 3) {

            if (numbers[digit][row] & (1 << (2 - col))) {
                drawRect(x + col * 3, y + row * 3,
                         2, 2, 255, 255, 255);
            }

            col++;
        }

        row++;
    }
}

// Draw score and level
void drawScore() {

    int digits[10];
    int count = 0;
    int number = score;

    if (number == 0) {
        digits[count] = 0;
        count++;
    }

    while (number > 0) {
        digits[count] = number % 10;
        number = number / 10;
        count++;
    }

    int i = count - 1;

    while (i >= 0) {
        drawDigit(150 + (count - 1 - i) * 12, 20, digits[i]);
        i--;
    }

    // BONUS: Display level
    drawDigit(30, 20, level);
}

// Get piece colour
void getColor(int type, int &r, int &g, int &b) {

    r = 0;
    g = 220;
    b = 255;

    if (type == 1) { r = 0; g = 80; b = 255; }
    if (type == 2) { r = 255; g = 150; b = 0; }
    if (type == 3) { r = 255; g = 220; b = 0; }
    if (type == 4) { r = 0; g = 220; b = 0; }
    if (type == 5) { r = 180; g = 0; b = 220; }
    if (type == 6) { r = 255; g = 0; b = 0; }
}

// Draw complete game
void drawGame() {

    drawRect(0, 0, img.W, img.H, 20, 20, 30);

    drawScore();

    // Draw board
    drawRect(24, 69, 252, 502, 150, 150, 150);
    drawRect(25, 70, 250, 500, 10, 10, 20);

    int y = 0;

    while (y < ROWS) {

        int x = 0;

        while (x < COLS) {

            if (board[y][x] != 0) {

                int r, g, b;
                getColor(board[y][x] - 1, r, g, b);

                drawRect(26 + x * SIZE, 71 + y * SIZE,
                         SIZE - 2, SIZE - 2, r, g, b);
            }

            x++;
        }

        y++;
    }

    // Draw falling piece
    y = 0;

    while (y < 4) {

        int x = 0;

        while (x < 4) {

            if (piece[y][x] == 1) {

                int r, g, b;
                getColor(pieceType, r, g, b);

                drawRect(26 + (pieceX + x) * SIZE,
                         71 + (pieceY + y) * SIZE,
                         SIZE - 2, SIZE - 2, r, g, b);
            }

            x++;
        }

        y++;
    }

    if (paused && !gameOver) {
        drawRect(75, 280, 150, 35, 80, 80, 100);
    }

    if (gameOver) {
        drawRect(40, 270, 220, 70, 30, 30, 30);
        drawRect(65, 290, 170, 8, 255, 50, 50);
    }
}

// Main function
int main() {

    srand((unsigned int)time(0));

    img.W = 300;
    img.H = 600;

    resetGame();

    cout << "TETRIS GAME" << endl;
    cout << "Left Arrow = Move Left" << endl;
    cout << "Right Arrow = Move Right" << endl;
    cout << "Up Arrow = Rotate" << endl;
    cout << "Down Arrow = Fast Drop" << endl;
    cout << "Space = Hard Drop" << endl;
    cout << "P = Pause" << endl;
    cout << "R = Restart" << endl;
    cout << "Q = Quit" << endl;

    while (display(img, 60)) {

        if (is_key_pressed('Q')) {
            close_display();
        }

        if (is_key_pressed('R') && gameOver) {
            resetGame();
        }

        if (is_key_pressed('P') && !gameOver) {
            paused = !paused;
        }

        if (!gameOver && !paused) {

            if (is_key_pressed(263)) {
                if (canMove(pieceX - 1, pieceY, piece)) {
                    pieceX--;
                }
            }

            if (is_key_pressed(262)) {
                if (canMove(pieceX + 1, pieceY, piece)) {
                    pieceX++;
                }
            }

            if (is_key_pressed(265)) {
                rotatePiece();
            }

            bool hardDrop = false;

            if (is_key_pressed(32)) {

                while (canMove(pieceX, pieceY + 1, piece)) {
                    pieceY++;
                }

                lockPiece();
                hardDrop = true;
            }

            double currentTime = get_time();
            double fallSpeed = 0.5;

            if (is_key_down(264)) {
                fallSpeed = 0.05;
            }

            if (!hardDrop && currentTime - lastFall >= fallSpeed) {
                moveDown();
                lastFall = currentTime;
            }
        }

        drawGame();
    }

    return 0;
}
