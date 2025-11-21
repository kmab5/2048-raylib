#include <stdlib.h>
#include "raylib.h"

// Func definition
void update(); // Update and draw one frame


// Game variables


int main()
{
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "2048");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        update();
    }

    CloseWindow();

    return 0;
}

// Update and draw game frame
static void update(void) {
    BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("This is a raylib example", 10, 40, 20, DARKGRAY);
        DrawFPS(10, 10);
    EndDrawing();
}
