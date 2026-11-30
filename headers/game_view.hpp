#pragma once
#include "raylib.h"
#include "game_model.hpp"

namespace Minesweeper {
    class GameView {
    public:
        void loadTextures();
        void drawCell(int row, int col, GameModel& model);
        void drawBoard(GameModel& model);
        void drawResetButton(GameModel& model, bool isPressed, bool isResetButtonHeld);
        void drawStatistics(GameModel& model);
        void drawTimer(GameModel& model);
        void unloadTextures();



        // board config
        int cellSize = 24;
        int boardX = 40;
        int boardY = 100;
        int resetX = 132;
        int resetY = 55;
        int resetSize = 32;

    private:
        Texture2D numbers[9];
        Texture2D covered;
        Texture2D revealed;
        Texture2D mineExploded;
        Texture2D mineResult;
        Texture2D flagged;
        Texture2D wrongFlagged;
        Texture2D questioned;
        Texture2D resetTexture[5];
    };
}