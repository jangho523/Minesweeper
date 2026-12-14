#include "raylib.h"
#include "game_manager.hpp"

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

Minesweeper::GameManager game;

void updateDrawFrame()
{
    game.update();

    BeginDrawing();
    ClearBackground(GetColor(0xFFF4E8FF));
    game.draw();
    EndDrawing();
}

int main()
{
    InitWindow(400, 600, "Minesweeper");
    SetTargetFPS(60);

    game.init();

#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop(updateDrawFrame, 0, 1);
#else
    while (!WindowShouldClose())
    {
        updateDrawFrame();
    }

    game.shutdown();
    CloseWindow();
#endif

    return 0;
}