#include "game_view.hpp"

namespace Minesweeper {
    void GameView::loadTextures() {
        // Numbers
        for (int i = 1; i <= 8; ++i) {
            numbers[i] = LoadTexture(TextFormat("resources/cell_%d.png", i));
        }
        covered = LoadTexture("resources/cell_covered.png");
        flagged = LoadTexture("resources/cell_flagged.png");
        wrongFlagged = LoadTexture("resources/cell_wrongflagged.png");
        mineExploded = LoadTexture("resources/cell_mineexploded.png");
        mineResult = LoadTexture("resources/cell_mineresult.png");
        questioned = LoadTexture("resources/cell_questioned.png");
        revealed = LoadTexture("resources/cell_revealed.png");
        clock = LoadTexture("resources/clock.png");
        for (int i = 0; i < 5; ++i) {
            resetTexture[i] = LoadTexture(TextFormat("resources/button_%d.png", i));
        }
        for (int i = 0; i < 8; ++i) {
            explosionParticle[i] = LoadTexture(TextFormat("resources/explosion_%d.png", i));
        }

        //for (int i = 1; i <= 8; ++i) {
        //    SetTextureFilter(numbers[i], TEXTURE_FILTER_BILINEAR);
        //}
        //SetTextureFilter(covered, TEXTURE_FILTER_BILINEAR);
        //SetTextureFilter(flagged, TEXTURE_FILTER_BILINEAR);
        //SetTextureFilter(wrongFlagged, TEXTURE_FILTER_BILINEAR);
        //SetTextureFilter(mineExploded, TEXTURE_FILTER_BILINEAR);
        //SetTextureFilter(mineResult, TEXTURE_FILTER_BILINEAR);
        //SetTextureFilter(questioned, TEXTURE_FILTER_BILINEAR);
        //SetTextureFilter(revealed, TEXTURE_FILTER_BILINEAR);
        //SetTextureFilter(questioned, TEXTURE_FILTER_BILINEAR);
        //for (int i = 0; i < 5; ++i) {
        //    SetTextureFilter(resetTexture[i], TEXTURE_FILTER_BILINEAR);
        //}
    }

    void GameView::drawCell(int row, int col, GameModel& model) {
        Cell& cell = model.getCell(row, col);

        Texture2D texture = covered;

        switch (cell.state) {
        case CellState::Revealed:
            if (cell.isExploded)
            {
                texture = mineExploded;
            }
            else if (cell.isMine)
            {
                texture = mineResult;
            }
            else if (cell.adjacentMines > 0)
            {
                texture = numbers[cell.adjacentMines];
            }
            else
            {
                texture = revealed;
            }
            break;

        case CellState::Flagged:
            if (cell.isWrongFlagged)
            {
                texture = wrongFlagged;
            }
            else
            {
                texture = flagged;
            }
            break;

        case CellState::Questioned:
            texture = questioned;
            break;
        }

        DrawTextureEx(texture, { (float)(leftMargin + col * cellSize), (float)(topMargin + row * cellSize) }, 0, cellSize / 16.0f, WHITE);
    }

    void GameView::drawBoard(GameModel& model) {
        for (int row = 0; row < model.getRows(); ++row) {
            for (int col = 0; col < model.getCols(); ++col) {
                drawCell(row, col, model);
            }
        }
    }

    void GameView::drawResetButton(GameModel& model, bool isPressed, bool isResetButtonHeld) {
        int index = 0;

        if (model.getGameState() == GameState::Lost)
        {
            index = 1;
        }
        if (model.getGameState() == GameState::Won)
        {
            index = 2;
        }
        if (isPressed && model.getGameState() == GameState::Playing)
        {
            index = 3;
        }
        if (isResetButtonHeld)
        {
            index = 4;
        }

        DrawTextureEx(resetTexture[index], { (float)(GetScreenWidth() - resetSize) / 2, (float)resetY }, 0, resetSize / (float)resetTexture[index].width, WHITE);
    }

    void GameView::drawStatistics(GameModel& model) {
        if (model.getGameState() != GameState::Playing)
        {
            DrawText(TextFormat("Left Clicks: %d", model.getLeftClicks()), leftMargin, topMargin + model.getRows() * cellSize + 20, 20, DARKGRAY);
            DrawText(TextFormat("Right Clicks: %d", model.getRightClicks()), leftMargin, topMargin + model.getRows() * cellSize + 20 + 25, 20, DARKGRAY);
        }
    }

    void GameView::drawTimer(GameModel& model) {
        DrawTextureEx(clock, { (float)(GetScreenWidth() / 2 + 40 ), (float)timerY + 10 }, 0, cellSize / 32.0f, WHITE);
        DrawText(TextFormat("%.1f", model.getTimer()), GetScreenWidth() / 2 + resetSize + 30, mineCountY + 3, 30, BLACK);
    }

    void GameView::drawDifficulty(GameModel& model) {
        DrawRectangleRounded({ (float)difficultyX, (float)difficultyY, (float)difficultySizeX, (float)difficultySizeY }, 0.2f, 8, GetColor(0xF7E5ACFF));

        switch (model.getGameDifficulty()) {
        case GameDifficulty::Easy:
            DrawText("Easy", difficultyX + 15, difficultyTextOffsetY, 20, BLACK);
            break;
        case GameDifficulty::Normal:
            DrawText("Normal", difficultyX + 7, difficultyTextOffsetY, 20, BLACK);
            break;
        case GameDifficulty::Hard:
            DrawText("Hard", difficultyX + 15, difficultyTextOffsetY, 20, BLACK);
            break;
        }
    }

    void GameView::drawTotalMines(GameModel& model) {
        DrawTextureEx(mineResult, { (float)leftMargin, (float)mineCountY }, 0, cellSize / 16.0f, WHITE);
        DrawText(TextFormat("%d", model.getMineCount()), (float)leftMargin + 34, (float)mineCountTextY, 20, DARKGRAY);
        DrawTextureEx(flagged, { (float)leftMargin + 60, (float)mineCountY }, 0, cellSize / 16.0f, WHITE);
        DrawText(TextFormat("%d", model.getFlagCount()), (float)leftMargin + 60 + 36, (float)mineCountTextY, 20, DARKGRAY);
    }

    void GameView::drawExplosionParticles(GameModel& model) {
        if (model.getIsMineExploded())
        {
            explosionTimer += GetFrameTime() * 20;

            if (explosionTimer >= 8)
            {
                explosionTimer = 0.0f;
                model.setIsMineExploded(false);
                return;
            }

            DrawTextureEx(explosionParticle[(int)explosionTimer], { (float)(leftMargin + model.getExplodedCol() * cellSize - cellSize), (float)(topMargin + model.getExplodedRow() * cellSize - cellSize) }, 0, cellSize / 16.0f, WHITE);}
    }

    void GameView::unloadTextures() {
        for (int i = 1; i <= 8; ++i) {
            UnloadTexture(numbers[i]);
        }
        UnloadTexture(covered);
        UnloadTexture(flagged);
        UnloadTexture(wrongFlagged);
        UnloadTexture(mineExploded);
        UnloadTexture(mineResult);
        UnloadTexture(questioned);
        UnloadTexture(revealed);
        UnloadTexture(clock);
        for (int i = 0; i < 5; ++i) {
            UnloadTexture(resetTexture[i]);
        }
		for (int i = 0; i < 8; ++i) {
			UnloadTexture(explosionParticle[i]);
		}
    }
}