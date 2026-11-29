#pragma once
#include "raylib.h"
#include "game_model.hpp"

namespace Minesweeper {
    class GameView {
    public:
        void loadTextures();
        void drawCell(int row, int col, GameModel& model);
        void drawBoard(GameModel& model);
        void unloadTextures();


        // board config
        int cellSize = 24;
        int boardX = 40;
        int boardY = 100;

    private:
        Texture2D numbers[9];
        Texture2D covered;
        Texture2D revealed;
        Texture2D mineExploded;
        Texture2D mineResult;
        Texture2D flagged;
        Texture2D questioned;
    };
}