#pragma once
#include "raylib.h"
#include "game_view.hpp"
#include "game_model.hpp"

namespace Minesweeper {
    class GameController {
    public:
        void handleInput(GameView& view, GameModel& model);
        bool isMouseHeld(GameView& view, GameModel& model);
        bool isResetButtonHeld(GameView& view);
        bool isCellPressed(int row, int col, GameView& view);

        bool getScaleClicked() const { return scaleClicked; }
        void setScaleClicked(bool value) { scaleClicked = value; }

    private:
        bool isInsideBoard(int x, int y, GameView& view, GameModel& model);
        bool scaleClicked = false;
        bool chordHeld = false;
        int chordRow = -1;
        int chordCol = -1;
    };
}

