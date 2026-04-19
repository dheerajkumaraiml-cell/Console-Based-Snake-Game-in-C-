
#include <iostream>
#include <conio.h>
#include <windows.h>
using namespace std;

// Cursor control
HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

void gotoxy(int x, int y) {
    COORD pos;
    pos.X = x;
    pos.Y = y;
    SetConsoleCursorPosition(hConsole, pos);
}

// Game settings
const int width = 30;
const int height = 20;

int x, y, foodX, foodY, score;
int tailX[100], tailY[100];
int nTail;

bool gameOver;

enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };
Direction dir;

// Setup
void Setup() {
    gameOver = false;
    dir = STOP;
    x = width / 2;
    y = height / 2;
    foodX = rand() % width;
    foodY = rand() % height;
    score = 0;
    nTail = 0;
}

// Draw ONLY ONCE (boundary)
void DrawBorder() {
    for (int i = 0; i < width + 2; i++) {
        gotoxy(i, 0);
        cout << "#";
        gotoxy(i, height + 1);
        cout << "#";
    }

    for (int i = 0; i < height; i++) {
        gotoxy(0, i + 1);
        cout << "#";
        gotoxy(width + 1, i + 1);
        cout << "#";
    }
}

// Draw snake + food
void Draw() {
    // Food
    gotoxy(foodX + 1, foodY + 1);
    cout << "F";

    // Head
    gotoxy(x + 1, y + 1);
    cout << "O";

    // Tail
    for (int i = 0; i < nTail; i++) {
        gotoxy(tailX[i] + 1, tailY[i] + 1);
        cout << "o";
    }

    // Score
    gotoxy(0, height + 3);
    cout << "Score: " << score << "   ";
}

// Input
void Input() {
    if (_kbhit()) {
        switch (_getch()) {
        case 'a': dir = LEFT; break;
        case 'd': dir = RIGHT; break;
        case 'w': dir = UP; break;
        case 's': dir = DOWN; break;
        case 'x': gameOver = true; break;
        }
    }
}

// Logic
void Logic() {
    // Erase previous tail
    gotoxy(x + 1, y + 1);
    cout << " ";

    for (int i = 0; i < nTail; i++) {
        gotoxy(tailX[i] + 1, tailY[i] + 1);
        cout << " ";
    }

    // Move tail
    int prevX = x;
    int prevY = y;

    for (int i = 0; i < nTail; i++) {
        int tempX = tailX[i];
        int tempY = tailY[i];

        tailX[i] = prevX;
        tailY[i] = prevY;

        prevX = tempX;
        prevY = tempY;
    }

    // Move head
    switch (dir) {
    case LEFT: x--; break;
    case RIGHT: x++; break;
    case UP: y--; break;
    case DOWN: y++; break;
    default: break;
    }

    // Wall collision (wrap)
    if (x >= width) x = 0;
    else if (x < 0) x = width - 1;

    if (y >= height) y = 0;
    else if (y < 0) y = height - 1;

    // Food
    if (x == foodX && y == foodY) {
        score += 10;
        foodX = rand() % width;
        foodY = rand() % height;
        nTail++;
    }
}

// Main
int main() {
    Setup();
    DrawBorder(); // draw once

    while (!gameOver) {
        Input();
        Logic();
        Draw();
        Sleep(100);
    }

    gotoxy(0, height + 5);
    cout << "Game Over! Final Score: " << score << endl;

    return 0;
}

