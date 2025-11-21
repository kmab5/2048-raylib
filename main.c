#include <stdlib.h>
#include <time.h>
#include "raylib.h"
#define GRID 10
#define WIDTH 600
#define BOX (WIDTH / GRID)

// Func definition
void update(); // Update and draw one frame
void generate(); // Generate random number and place it on the grid
void move(int direction); // Move the board in the direction (0 - up, 1 - right, 2 - down, 3 - left)
Color randColor(int num); // Generate the random color for that number
int checkEmpty(); // Check whether the board is full (0) or not (1) and whether there is 2048 or not (2)
void initialize(); // Reset all game variables

// Game variables
int board[GRID][GRID] = {0};
int gameState = 1; // 0 - not playing, 1 - playing, 2 - 2048 achieved, 3 - lost
int score = 0;

int color;

int main() {
    srand(time(NULL));

    color = rand();

    const int screenWidth = WIDTH + 20;
    const int screenHeight = WIDTH + 70;

    for(int i = 0; i < 99; i++) generate();

    InitWindow(screenWidth, screenHeight, "2048");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        if((IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_SPACE)) && (gameState == 0 || gameState == 3)) {
            initialize();
            gameState = 1;
        }else if(gameState == 2){
            if(IsKeyPressed(KEY_LEFT)) initialize();
            else if(IsKeyPressed(KEY_RIGHT)) gameState = 1;
        } else if(gameState == 1) {
            if(IsKeyPressed(KEY_UP)) move(0);
            else if(IsKeyPressed(KEY_RIGHT)) move(1);
            else if(IsKeyPressed(KEY_DOWN)) move(2);
            else if(IsKeyPressed(KEY_LEFT)) move(3);
            else if(IsKeyPressed(KEY_SPACE)) generate();
        }
        update();
    }

    CloseWindow();

    return 0;
}

// Update and draw game frame
void update() {
    BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("2048", 10, 10, 40, DARKGRAY);
        DrawText(TextFormat("Score: %d", score), WIDTH / 2, 30, 20, DARKGRAY);
        DrawRectangle(8, 58, WIDTH + 4, WIDTH + 4, GRAY);
        DrawRectangle(10, 60, WIDTH, WIDTH, RAYWHITE);
        for(int i = 1; i < GRID; i++) {
            DrawRectangle(10 + i * BOX, 60, 2, WIDTH, GRAY);
            DrawRectangle(10, 60 + i * BOX, WIDTH, 2, GRAY);
        }
        for(int i = 0; i < GRID; i++) {
            for(int j = 0; j < GRID; j++) {
                if(board[i][j] == 0) continue;
                DrawRectangle(10 + i * BOX, 60 + j * BOX, BOX, BOX, randColor(board[i][j]));
                DrawText(TextFormat("%d", board[i][j]), 20 + i * BOX, 63 + j * BOX, (board[i][j] < 100 ? BOX - 10 : BOX / 2), BLACK);
            }
        }
        if(!gameState) { // Not playing
            DrawRectangle(20, 100, WIDTH - 36, 40, GRAY);
            DrawRectangle(22, 102, WIDTH - 40, 36, RAYWHITE);
            DrawText("Click any arrow keys to start game.", 30, 110, 30, DARKGRAY);
        } else if(gameState == 2) { // 2048 achieved
            DrawRectangle(20, 100, WIDTH - 40, 80, GRAY);
            DrawRectangle(22, 102, WIDTH - 44, 76, RAYWHITE);
            DrawText("2048! Press Left to start again,\nRight to continue.", 30, 110, 30, DARKGRAY);
        } else if(gameState == 3) { // Lost
            DrawRectangle(20, 100, WIDTH - 40, 80, GRAY);
            DrawRectangle(22, 102, WIDTH - 44, 76, RAYWHITE);
            DrawText("You Lost! Click any arrow keys to\nstart new game.", 30, 110, 30, DARKGRAY);
        }
        // DrawFPS(10, 10);
    EndDrawing();
}

void initialize() {
    for (int i = 0; i < GRID; i++) {
        for (int j = 0; j < GRID; j++) {
            board[i][j] = 0;
        }
    }
    score = 0;
    gameState = 0;
    update();
}

void generate() {
    if(checkEmpty()) {
        int x = rand() % GRID;
        int y = rand() % GRID;
        int val = rand() % 6;
        if(board[x][y] != 0) {
            generate();
            return;
        }
        board[x][y] = (val == 0 ? 8 : (val == 2 || val == 3 ? 4 : 2));
    }
}

void move(int direction) {
    int moved = 0;
    if(direction == 0) { // UP

    } else if(direction == 1) { // RIGHT

    } else if(direction == 2) { // DOWN

    } else if(direction == 3) { // LEFT

    }
    if(checkEmpty()) {
        if(checkEmpty() == 2) gameState = 2;
        if(moved) generate();
    } else gameState = 3;
}

Color randColor(int num) {
    return CLITERAL(Color){ (color * num * 2313) % 256, (color * num * 7021) % 256, (color * num * 2023) % 256, 128 };
}

int checkEmpty() {
    for(int i = 0; i < GRID; i++) {
        for(int j = 0; j < GRID; j++) {
            if(board[i][j] == 0) return 1;
            if(board[i][j] == 2048) return 2;
        }
    }
    return 0;
}