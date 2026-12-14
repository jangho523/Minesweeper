#pragma once
#include "raylib.h"
#include "game_model.hpp"
#include <vector>

namespace Minesweeper {
    struct Confetti {
        Vector2 position;
        Vector2 velocity;
        float size;
        Color colour;
    };

    struct CellFragment
    {
        Vector2 position;
        Vector2 velocity;
        float size;
        float lifetime;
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
        void drawTitle();
        void drawScaleButton(float scale);
        void createCellFragments(int row, int col);
        void updateCellFragments(float deltaTime);
        void drawCellFragments();

        // board config
        int width = 0;
        int cellSize = 32;
        int leftMargin = 20;
        int rightMargin = 20;
        int topMargin = 0;
        int boardY = 180;
        int bottomMargin = 20;
        int resetY = 115;
        int resetSize = 48;
        int timerX = 120;
        int timerY = 120;
        int difficultyX = 20;
        int difficultyY = 85;
        int difficultySizeX = 80;
        int difficultySizeY = 30;
        int difficultyTextOffsetX = 37;
        int difficultyTextOffsetY = 89;
        int mineCountY = 130;
        int mineCountTextY = 137;
        int scaleX = 0;
        int scaleY = 85;
        int scaleSizeX = 80;
        int scaleSizeY = 30;

        // when mouse pressing
        int pressedRow = -1;
        int pressedCol = -1;

        bool chordPressed = false;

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
        std::vector<CellFragment> cellFragments;

        float explosionTimer = 0.0f;
        Confetti confetti[100];

        Font titleFont;
    };
}