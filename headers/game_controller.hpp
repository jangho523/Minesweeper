#pragma once
#include "raylib.h"
#include "game_view.hpp"
#include "game_model.hpp"

namespace Minesweeper {
    class GameController {
    public:
        void handleInput(GameView& view, GameModel& model);

    private:
        bool isInsideBoard(int x, int y, GameView& view, GameModel& model);
    };
}
