#include "game_controller.hpp"

namespace Minesweeper {
    void GameController::handleInput(GameView& view, GameModel& model) {
        // Revealing
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && !view.chordPressed && isInsideBoard(GetMouseX(), GetMouseY(), view, model))
        {
            int row = (GetMouseY() - view.boardY - view.topMargin) / view.cellSize;
            int col = (GetMouseX() - view.leftMargin) / view.cellSize;

            model.revealCell(row, col);
        }

        // Toggling (Covered -> Flagged -> Questioned -> Covered)
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT) && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && isInsideBoard(GetMouseX(), GetMouseY(), view, model))
        {
            int row = (GetMouseY() - view.boardY - view.topMargin) / view.cellSize;
            int col = (GetMouseX() - view.leftMargin) / view.cellSize;

            model.toggleFlag(row, col);
        }

        // Chording
        if (view.chordPressed && (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) || IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) && isInsideBoard(GetMouseX(), GetMouseY(), view, model))
        {
            int row = (GetMouseY() - view.boardY - view.topMargin) / view.cellSize;
            int col = (GetMouseX() - view.leftMargin) / view.cellSize;

            model.chording(row, col);
        }

        // Reset
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(GetMousePosition(), { (float)(view.width - view.resetSize) / 2, (float)(view.resetY + view.topMargin), (float)view.resetSize, (float)view.resetSize }))
        {
            model.reset();
        }

        // Difficulty
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(GetMousePosition(), { (float)view.difficultyX, (float)view.difficultyY + view.topMargin, (float)view.difficultySizeX, (float)view.difficultySizeY }))
        {
            model.changeDifficulty();
        }

        // Scale
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(GetMousePosition(),{ (float)view.scaleX, (float)(view.scaleY + view.topMargin), (float)view.scaleSizeX, (float)view.scaleSizeY}))
        {
            scaleClicked = true;
        }

        // when mouse pressing, show reveal image
        view.pressedRow = -1;
        view.pressedCol = -1;

        if (model.getGameState() == GameState::Playing &&
            IsMouseButtonDown(MOUSE_BUTTON_LEFT) &&
            isInsideBoard(GetMouseX(), GetMouseY(), view, model))
        {
            int row = (GetMouseY() - view.boardY - view.topMargin) / view.cellSize;
            int col = (GetMouseX() - view.leftMargin) / view.cellSize;

            if (isCellPressed(row, col, view))
            {
                view.pressedRow = row;
                view.pressedCol = col;
            }
        }

        view.chordPressed = IsMouseButtonDown(MOUSE_BUTTON_LEFT) && IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
    }
    

    bool GameController::isInsideBoard(int x, int y, GameView& view, GameModel& model)
    {
        return x >= view.leftMargin && x < view.leftMargin + model.getCols() * view.cellSize &&
            y >= view.boardY + view.topMargin &&
            y < view.boardY + view.topMargin + model.getRows() * view.cellSize;
    }

    bool GameController::isMouseHeld(GameView& view, GameModel& model) {
        return IsMouseButtonDown(MOUSE_BUTTON_LEFT) && isInsideBoard(GetMouseX(), GetMouseY(), view, model);
    }

    bool GameController::isResetButtonHeld(GameView& view) {
        return IsMouseButtonDown(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(GetMousePosition(),{ (float)(view.width - view.resetSize) / 2, (float)view.resetY + view.topMargin, (float)view.resetSize, (float)view.resetSize });
    }

    bool GameController::isCellPressed(int row, int col, GameView& view)
    {
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            return false;
        }

        int mouseRow = (GetMouseY() - view.boardY - view.topMargin) / view.cellSize;
        int mouseCol = (GetMouseX() - view.leftMargin) / view.cellSize;

        return mouseRow == row && mouseCol == col;
    }
}