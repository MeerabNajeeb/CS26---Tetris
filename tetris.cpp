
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

int score = 0;
int gameOver = false;
int paused = false;

int piece[4][4];
int pieceX;
int pieceY;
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

// Set one pixel
void setPixel(int x, int y, int r, int g, int b) {
    if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
        img.pic[y][x][0] = r;
        img.pic[y][x][1] = g;
        img.pic[y][x][2] = b;
    }
}

// Draw a rectangle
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

// Small font for displaying score and messages
int getFontRow(char ch, int row) {
    static const unsigned char font[36][7] = {
        {14,17,19,21,25,17,14},
        {4,12,4,4,4,4,14},
        {14,17,1,2,4,8,31},
        {30,1,1,14,1,1,30},
        {2,6,10,18,31,2,2},
        {31,16,16,30,1,1,30},
        {14,16,16,30,17,17,14},
        {31,1,2,4,8,8,8},
        {14,17,17,14,17,17,14},
        {14,17,17,15,1,1,14},

        {14,17,17,31,17,17,17},
        {30,17,17,30,17,17,30},
        {14,17,16,16,16,17,14},
        {28,18,17,17,17,18,28},
        {31,16,16,30,16,16,31},
        {31,16,16,30,16,16,16},
        {14,17,16,23,17,17,15},
        {17,17,17,31,17,17,17},
        {14,4,4,4,4,4,14},
        {7,2,2,2,2,18,12},
        {17,18,20,24,20,18,17},
        {16,16,16,16,16,16,31},
        {17,27,21,21,17,17,17},
        {17,25,21,19,17,17,17},
        {14,17,17,17,17,17,14},
        {30,17,17,30,16,16,16},
        {14,17,17,17,21,18,13},
        {30,17,17,30,20,18,17},
        {15,16,16,14,1,1,30},
        {31,4,4,4,4,4,4},
        {17,17,17,17,17,17,14},
        {17,17,17,17,17,10,4},
        {17,17,17,21,21,21,10},
        {17,17,10,4,10,17,17},
        {17,17,10,4,4,4,4},
        {31,1,2,4,8,16,31}
    };

    int index = -1;

    if (ch >= '0' && ch <= '9') {
        index = ch - '0';
    }
    else if (ch >= 'A' && ch <= 'Z') {
        index = ch - 'A' + 10;
    }

    if (index == -1) return 0;

    return font[index][row];
}

// Draw text
void drawText(int x, int y, const char text[],
              int scale, int r, int g, int b) {
    int i = 0;

    while (text[i] != '\0') {
        int row = 0;

        while (row < 7) {
            int bits = getFontRow(text[i], row);
            int col = 0;

            while (col < 5) {
                if (bits & (1 << (4 - col))) {
                    drawRect(x + col * scale,
                             y + row * scale,
                             scale, scale, r, g, b);
                }

                col++;
            }

            row++;
        }

        x += 6 * scale;
        i++;
    }
}

// Convert score into characters
void drawNumber(int x, int y, int number) {
    char digits[12];
    int count = 0;

    if (number == 0) {
        digits[count] = '0';
        count++;
    }

    while (number > 0) {
        digits[count] = '0' + number % 10;
        number = number / 10;
        count++;
    }

    int i = count - 1;

    while (i >= 0) {
        char one[2];

        one[0] = digits[i];
        one[1] = '\0';

        drawText(x, y, one, 2, 255, 255, 255);

        x += 14;
        i--;
    }
}

// Check whether the piece can move to a position
bool canMove(int newX, int newY, int newPiece[4][4]) {
    int y = 0;

    while (y < 4) {
        int x = 0;

        while (x < 4) {
            if (newPiece[y][x] == 1) {
                int boardX = newX + x;
                int boardY = newY + y;

                if (boardX < 0 || boardX >= COLS ||
                    boardY >= ROWS) {
                    return false;
                }

                if (boardY >= 0 && board[boardY][boardX] != 0) {
                    return false;
                }
            }

            x++;
        }

        y++;
    }

    return true;
}

// Create a new piece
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

// Rotate the piece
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

// Clear completed rows
void clearRows() {
    int y = ROWS - 1;
    int cleared = 0;

    while (y >= 0) {
        int full = true;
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
}

// Place the piece on the board
void lockPiece() {
    int y = 0;

    while (y < 4) {
        int x = 0;

        while (x < 4) {
            if (piece[y][x] == 1) {
                int boardX = pieceX + x;
                int boardY = pieceY + y;

                if (boardY >= 0 && boardY < ROWS &&
                    boardX >= 0 && boardX < COLS) {
                    board[boardY][boardX] = pieceType + 1;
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

// Reset the game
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
    gameOver = false;
    paused = false;

    newPiece();
    lastFall = get_time();
}

// Draw board and falling piece
void drawGame() {
    // Background
    drawRect(0, 0, img.W, img.H, 20, 20, 30);

    // Score
    drawText(15, 15, "SCORE", 2, 255, 255, 255);
    drawNumber(100, 15, score);

    // Board background
    drawRect(24, 69, 252, 502, 150, 150, 150);
    drawRect(25, 70, 250, 500, 10, 10, 20);

    int y = 0;

    while (y < ROWS) {
        int x = 0;

        while (x < COLS) {
            int color = board[y][x];

            if (color != 0) {
                int r = 0;
                int g = 0;
                int b = 0;

                if (color == 1) { r = 0; g = 220; b = 255; }
                if (color == 2) { r = 0; g = 80; b = 255; }
                if (color == 3) { r = 255; g = 150; b = 0; }
                if (color == 4) { r = 255; g = 220; b = 0; }
                if (color == 5) { r = 0; g = 220; b = 0; }
                if (color == 6) { r = 180; g = 0; b = 220; }
                if (color == 7) { r = 255; g = 0; b = 0; }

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
                int r = 255;
                int g = 255;
                int b = 255;

                if (pieceType == 0) { r = 0; g = 220; b = 255; }
                if (pieceType == 1) { r = 0; g = 80; b = 255; }
                if (pieceType == 2) { r = 255; g = 150; b = 0; }
                if (pieceType == 3) { r = 255; g = 220; b = 0; }
                if (pieceType == 4) { r = 0; g = 220; b = 0; }
                if (pieceType == 5) { r = 180; g = 0; b = 220; }
                if (pieceType == 6) { r = 255; g = 0; b = 0; }

                drawRect(26 + (pieceX + x) * SIZE,
                         71 + (pieceY + y) * SIZE,
                         SIZE - 2, SIZE - 2, r, g, b);
            }

            x++;
        }

        y++;
    }

    // Pause message
    if (paused && !gameOver) {
        drawText(90, 300, "PAUSED", 2, 255, 255, 255);
    }

    // Game over message
    if (gameOver) {
        drawRect(40, 270, 220, 70, 30, 30, 30);
        drawText(65, 280, "GAME OVER", 2, 255, 50, 50);
        drawText(80, 315, "PRESS R", 2, 255, 255, 255);
    }
}

int main() {
    srand((unsigned int)time(0));

    img.W = 300;
    img.H = 600;

    resetGame();

    cout << "TETRIS GAME\n";
    cout << "Left Arrow  = Move Left\n";
    cout << "Right Arrow = Move Right\n";
    cout << "Up Arrow    = Rotate\n";
    cout << "Down Arrow  = Fast Drop\n";
    cout << "Space       = Hard Drop\n";
    cout << "P           = Pause\n";
    cout << "R           = Restart\n";
    cout << "Q           = Quit\n";

    while (display(img, 60)) {

        if (is_key_pressed('Q')) {
            close_display();
        }

        if (is_key_pressed('R')) {
            if (gameOver) {
                resetGame();
            }
        }

        if (is_key_pressed('P') && !gameOver) {
            paused = !paused;
        }

        if (!gameOver && !paused) {

            // Move left
            if (is_key_pressed(263)) {
                if (canMove(pieceX - 1, pieceY, piece)) {
                    pieceX--;
                }
            }

            // Move right
            if (is_key_pressed(262)) {
                if (canMove(pieceX + 1, pieceY, piece)) {
                    pieceX++;
                }
            }

            // Rotate
            if (is_key_pressed(265)) {
                rotatePiece();
            }

            // Hard drop
            if (is_key_pressed(32)) {
                while (canMove(pieceX, pieceY + 1, piece)) {
                    pieceY++;
                }

                lockPiece();
            }

            // Automatic falling and soft drop
            double currentTime = get_time();
            double fallSpeed = 0.5;

            if (is_key_down(264)) {
                fallSpeed = 0.05;
            }

            if (currentTime - lastFall >= fallSpeed) {
                moveDown();
                lastFall = currentTime;
            }
        }

        drawGame();
    }

    return 0;
}
