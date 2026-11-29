#include "game_view.hpp"

namespace Minesweeper {
	void GameView::loadTextures() {
        // Numbers
        for (int i = 1; i <= 8; ++i) {
            numbers[i] = LoadTexture(TextFormat("resources/cell_%d.png", i)
            );
        }
        covered = LoadTexture("resources/cell_covered.png");
        flagged = LoadTexture("resources/cell_flagged.png");
        mineExploded = LoadTexture("resources/cell_mineexploded.png");
        mineResult = LoadTexture("resources/cell_mineresult.png");
        questioned = LoadTexture("resources/cell_questioned.png");
        revealed = LoadTexture("resources/cell_revealed.png");

        //SetTextureFilter(covered, TEXTURE_FILTER_BILINEAR);
	}

    void GameView::drawCell(int row, int col, GameModel& model) {
        Cell& cell = model.getCell(row, col);

        Texture2D texture = covered;

        switch (cell.state) {
        case CellState::Revealed:
            if (cell.isMine)
                texture = mineExploded;
            else if (cell.adjacentMines > 0)
                texture = numbers[cell.adjacentMines];
            else
                texture = revealed;
            break;

        case CellState::Flagged:
            texture = flagged;
            break;

        case CellState::Questioned:
            texture = questioned;
            break;
        }

        DrawTextureEx(texture, { (float)(boardX + col * cellSize), (float)(boardY + row * cellSize) }, 0, cellSize / 16.0f, WHITE);
    }

    void GameView::drawBoard(GameModel& model) {
        for (int row = 0; row < model.getRows(); ++row) {
            for (int col = 0; col < model.getCols(); ++col) {
                drawCell(row, col, model);
            }
        }
    }

    void GameView::unloadTextures() {
        for (int i = 1; i <= 8; ++i) {
            UnloadTexture(numbers[i]);
        }
        UnloadTexture(covered);
        UnloadTexture(flagged);
        UnloadTexture(mineExploded);
        UnloadTexture(mineResult);
        UnloadTexture(questioned);
        UnloadTexture(revealed);
    }
}