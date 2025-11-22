#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "raylib.h"
#define GRID 10
#define WIDTH 600
#define BOX (WIDTH / GRID)

// Func definition
void update(); // Update and draw one frame
void generate(); // Generate random number and place it on the grid
int move(int direction, int merged); // Move the board in the direction (0 - up, 1 - right, 2 - down, 3 - left)
void merge(int direction); // Merge blocks after moving
Color randColor(int num); // Generate the random color for that number
int checkEmpty(); // Check whether the board is full (0) or not (1) and whether there is 2048 or not (2)
void initialize(); // Reset all game variables

// Game variables
int board[GRID][GRID] = {0};
int gameState = 1; // 0 - not playing, 1 - playing, 2 - 2048 achieved, 3 - lost, 4 - 2048+ playing
int score = 0; // Current score
int highscore = 0; // High score

int color;

int main() {
    srand(time(NULL));

    color = rand();

    const int screenWidth = WIDTH + 20;
    const int screenHeight = WIDTH + 70;
    Image icon = LoadImage("./resources/2048.png");

    board[1][1] = 1024;
    board[1][2] = 1024;
    for(int i = 0; i < 50; i++) generate();

    InitWindow(screenWidth, screenHeight, "2048");
    SetTargetFPS(60);

    SetWindowIcon(icon);

    FILE* gameData; // File pointer to ./data.dat

    gameData = fopen("./data.dat", "r");

    if(gameData == NULL) {
        printf("Error when creating/reading data");
    }

    fscanf(gameData, "%d", &highscore);

    fclose(gameData);

    while (!WindowShouldClose()) {
        if((IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_SPACE)) && (gameState == 0 || gameState == 3)) {
            if(score > 0 && score > highscore) {
                gameData = fopen("./data.dat", "w");
                if(gameData == NULL) {
                    printf("Error when writing the file");
                }
                highscore = score;
                fprintf(gameData, "%d", highscore);
                fclose(gameData);
            }
            initialize();
            gameState = 1;
            generate();
        }else if(gameState == 2){
            if(IsKeyPressed(KEY_LEFT)) gameState = 0;
            else if(IsKeyPressed(KEY_RIGHT)) gameState = 4;
        } else if(gameState == 1 || gameState == 4) {
            if(IsKeyPressed(KEY_UP)) {
                if(!move(0, 0)) {
                    merge(0);
                }
            } else if(IsKeyPressed(KEY_RIGHT)) {
                if(!move(1, 0)) {
                    merge(1);
                }
            }
            else if(IsKeyPressed(KEY_DOWN)) {
                if(!move(2, 0)) {
                    merge(2);
                }
            }
            else if(IsKeyPressed(KEY_LEFT)) {
                if(!move(3, 0)) {
                    merge(3);
                }
            }
            else if(IsKeyPressed(KEY_SPACE)) {
                generate();
            }
        }
        update();
    }

    if(score > 0 && score > highscore) {
        gameData = fopen("./data.dat", "w");
        if(gameData == NULL) {
            printf("Error when writing the file");
        }
        highscore = score;
        fprintf(gameData, "%d", highscore);
        fclose(gameData);
    }

    CloseWindow();

    return 0;
}

// Update and draw game frame
void update() {
    BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("2048", 10, 10, 40, DARKGRAY);
        DrawText(TextFormat("Score: %d", score), WIDTH / 2, 30, 18, DARKGRAY);
        DrawText(TextFormat("High Score: %d", highscore), WIDTH / 2, 10, 18, DARKGRAY);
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
                DrawText(TextFormat("%d", board[i][j]), 20 + i * BOX, 63 + j * BOX, (board[i][j] < 30 ? BOX - 10 : (board[i][j] > 1000 ? BOX / 3 : BOX / 2)), BLACK);
            }
        }
        if(!gameState) { // Not playing
            DrawRectangle(20, 150, WIDTH - 36, 40, GRAY);
            DrawRectangle(22, 152, WIDTH - 40, 36, RAYWHITE);
            DrawText("Click any arrow keys to start game.", 30, 150, 30, DARKGRAY);
        } else if(gameState == 2) { // 2048 achieved
            DrawRectangle(20, 150, WIDTH - 40, 80, GRAY);
            DrawRectangle(22, 152, WIDTH - 44, 76, RAYWHITE);
            DrawText("2048! Press Left to start again,\nRight to continue.", 30, 150, 30, DARKGRAY);
        } else if(gameState == 3) { // Lost
            DrawRectangle(20, 150, WIDTH - 40, 80, GRAY);
            DrawRectangle(22, 152, WIDTH - 44, 76, RAYWHITE);
            DrawText("You Lost! Click any arrow keys to\nstart new game.", 30, 150, 30, DARKGRAY);
        }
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

void merge(int direction) {
    int merged = 0;
    if(direction == 0) { // up
        for(int i = 0; i < GRID; i++) {
            for (int j = 1; j < GRID; j++) {
                if(board[i][j] == board[i][j - 1]) {
                    board[i][j - 1] += board[i][j];
                    board[i][j] = 0;
                    score += board[i][j - 1];
                    merged = 1;
                }
            }
        }
    } else if(direction == 1) { // right
        for(int i = 0; i < GRID; i++) {
            for (int j = GRID - 2; j >= 0; j--) {
                if(board[j][i] == board[j + 1][i]) {
                    board[j + 1][i] += board[j][i];
                    board[j][i] = 0;
                    score += board[j + 1][i];
                    merged = 1;
                }
            }
        }
    } else if(direction == 2) { // down
        for(int i = 0; i < GRID; i++) {
            for (int j = GRID - 2; j >= 0; j--) {
                if(board[i][j] == board[i][j + 1]) {
                    board[i][j + 1] += board[i][j];
                    board[i][j] = 0;
                    score += board[i][j + 1];
                    merged = 1;
                }
            }
        }
    } else if(direction == 3) { // left
        for(int i = 0; i < GRID; i++) {
            for (int j = 1; j < GRID; j++) {
                if(board[j][i] == board[j - 1][i]) {
                    board[j - 1][i] += board[j][i];
                    board[j][i] = 0;
                    score += board[j - 1][i];
                    merged = 1;
                }
            }
        }
    }

    if(merged) {
        move(direction, merged);
    }
}

int move(int direction, int merged) {
    int moved = 0;
    if(direction == 0) { // UP
        for(int i = 0; i < GRID; i++) {
            int ptr = 0;
            while(board[i][ptr] != 0 && ptr < GRID - 1) {
                ptr++;
            }
            if(ptr >= GRID - 1) continue;
            for(int j = ptr + 1; j < GRID; j++) {
                if(board[i][j] == 0) continue;
                board[i][ptr] = board[i][j];
                board[i][j] = 0;
                ptr++;
                moved = 1;
                if(ptr >= GRID - 1) break;
            }
        }
    } else if(direction == 1) { // RIGHT
        for(int i = 0; i < GRID; i++) {
            int ptr = GRID - 1;
            while(board[ptr][i] != 0 && ptr > 0) {
                ptr--;
            }
            if(ptr <= 0) continue;
            for(int j = ptr - 1; j >= 0; j--) {
                if(board[j][i] == 0) continue;
                board[ptr][i] = board[j][i];
                board[j][i] = 0;
                ptr--;
                moved = 1;
                if(ptr <= 0) break;
            }
        }
    } else if(direction == 2) { // DOWN
        for(int i = 0; i < GRID; i++) {
            int ptr = GRID - 1;
            while(board[i][ptr] != 0 && ptr > 0) {
                ptr--;
            }
            if(ptr <= 0) continue;
            for(int j = ptr - 1; j >= 0; j--) {
                if(board[i][j] == 0) continue;
                board[i][ptr] = board[i][j];
                board[i][j] = 0;
                ptr--;
                moved = 1;
                if(ptr <= 0) break;
            }
        }
    } else if(direction == 3) { // LEFT
        for(int i = 0; i < GRID; i++) {
            int ptr = 0;
            while(board[ptr][i] != 0 && ptr < GRID - 1) {
                ptr++;
            }
            if(ptr >= GRID - 1) continue;
            for(int j = ptr + 1; j < GRID; j++) {
                if(board[j][i] == 0) continue;
                board[ptr][i] = board[j][i];
                board[j][i] = 0;
                ptr++;
                moved = 1;
                if(ptr >= GRID - 1) break;
            }
        }
    }

    if(moved && !merged) {
        merge(direction);
    }

    if(checkEmpty()) {
        if(checkEmpty() == 2 && gameState == 1) gameState = 2;
        if(moved) generate();
    } else gameState = 3;

    return moved;
}

Color randColor(int num) {
    return CLITERAL(Color){ (color * num * 2313) % 256, (color * num * 7021) % 256, (color * num * 2023) % 256, 128 };
}

int checkEmpty() {
    int empty = 0;
    for(int i = 0; i < GRID; i++) {
        for(int j = 0; j < GRID; j++) {
            if(board[i][j] == 2048) return 2;
            if(board[i][j] == 0) empty = 1;
        }
    }
    return empty;
}