#include "game_controller.hpp"

void Minesweeper::GameController::handleInput(GameView& view, GameModel& model) {
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && isInsideBoard(GetMouseX(), GetMouseY(), view, model))
    {
        int row = (GetMouseY() - view.boardY) / view.cellSize;
        int col = (GetMouseX() - view.boardX) / view.cellSize;

        model.revealCell(row, col);
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && isInsideBoard(GetMouseX(), GetMouseY(), view, model))
    {
        int row = (GetMouseY() - view.boardY) / view.cellSize;
        int col = (GetMouseX() - view.boardX) / view.cellSize;

        model.toggleFlag(row, col);
    }
}

bool Minesweeper::GameController::isInsideBoard(int x, int y, GameView& view, GameModel& model) {
    return x >= view.boardX && x < view.boardX + model.getCols() * view.cellSize &&
        y >= view.boardY && y < view.boardY + model.getRows() * view.cellSize;
}
