#include "game_controller.hpp"

namespace Minesweeper {
    void GameController::handleInput(GameView& view, GameModel& model) {
        // Revealing
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && isInsideBoard(GetMouseX(), GetMouseY(), view, model))
        {
            int row = (GetMouseY() - view.boardY) / view.cellSize;
            int col = (GetMouseX() - view.boardX) / view.cellSize;

            model.revealCell(row, col);
        }

        // Toggling (Covered -> Flagged -> Questioned -> Covered)
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && isInsideBoard(GetMouseX(), GetMouseY(), view, model))
        {
            int row = (GetMouseY() - view.boardY) / view.cellSize;
            int col = (GetMouseX() - view.boardX) / view.cellSize;

            model.toggleFlag(row, col);
        }

        // Reset
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(GetMousePosition(),{ (float)view.resetX, (float)view.resetY, (float)view.resetSize, (float)view.resetSize }))
        {
            model.reset();
        }


    }

    bool GameController::isInsideBoard(int x, int y, GameView& view, GameModel& model) {
        return x >= view.boardX && x < view.boardX + model.getCols() * view.cellSize &&
            y >= view.boardY && y < view.boardY + model.getRows() * view.cellSize;
    }

    bool GameController::isMouseHeld(GameView& view, GameModel& model) {
        return IsMouseButtonDown(MOUSE_BUTTON_LEFT) && isInsideBoard(GetMouseX(), GetMouseY(), view, model);
    }

    bool GameController::isResetButtonHeld(GameView& view) {
        return IsMouseButtonDown(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(GetMousePosition(),
                { (float)view.resetX, (float)view.resetY, (float)view.resetSize, (float)view.resetSize });
    }
}