#include "calculator.h"

int main() {
    InitWindow(400, 600, "Calculator");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        // Update
        UpdateEverything();
        // Draw
        BeginDrawing();
        ClearBackground(BLACK);

        DrawEverything();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}