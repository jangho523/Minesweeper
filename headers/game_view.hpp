#pragma once
#include "raylib.h"
#include "game_model.hpp"

namespace Minesweeper {
    struct Confetti {
        Vector2 position;
        Vector2 velocity;
        float size;
        Color colour;
    };

    class GameView {
    public:
        void loadTextures();
        void drawCell(int row, int col, GameModel& model);
        void drawBoard(GameModel& model);
        void drawResetButton(GameModel& model, bool isPressed, bool isResetButtonHeld);
        void drawStatistics(GameModel& model);
        void drawTimer(GameModel& model);
        void drawDifficulty(GameModel& model);
        void drawTotalMines(GameModel& model);
        void drawExplosionParticle(GameModel& model);
        void drawConfettiParticle(GameModel& model);
        void unloadTextures();
        void createConfetti();
        void updateConfetti(float deltatime);

        // board config
        int cellSize = 32;
        int leftMargin = 20;
        int rightMargin = 20;
        int topMargin = 100;
        int bottomMargin = 100;
        int resetY = 40;
        int resetSize = 48;
        int timerY = 45;
        int difficultyX = 20;
        int difficultyY = 12;
        int difficultySizeX = 80;
        int difficultySizeY = 30;
        int difficultyTextOffsetX = 10;
        int difficultyTextOffsetY = 17;
        int mineCountY = 55;
        int mineCountTextY = 62;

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
        Texture2D explosionParticle[8];
        Texture2D clock;

        float explosionTimer = 0.0f;
        Confetti confetti[100];
    };
}