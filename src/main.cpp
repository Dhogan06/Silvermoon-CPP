#include "../libs/raylib-6.0_linux_amd64/include/raylib.h"

int main(int argc, char* argv[])
{
    const int screenWidth = 800;
    const int screenHeight = 450;
    const char *title = "Hello, World!";
    
    InitWindow(screenWidth, screenHeight, title);

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(BLACK);
        EndDrawing();
    }

    return 0;
}