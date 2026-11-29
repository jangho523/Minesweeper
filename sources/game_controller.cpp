#include "game_controller.hpp"

void Minesweeper::GameController::handleInput(GameView& view, GameModel& model)
{
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        int x = GetMouseX();
        int y = GetMouseY();

        if (x < view.boardX || x >= view.boardX + 9 * view.cellSize ||
            y < view.boardY || y >= view.boardY + 9 * view.cellSize)
            return;

        int row = (y - view.boardY) / view.cellSize;
        int col = (x - view.boardX) / view.cellSize;

        model.revealCell(row, col);
    }
}
