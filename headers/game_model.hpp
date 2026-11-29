#pragma once
#include <vector>

namespace Minesweeper {
    enum class CellState
    {
        Covered,
        Revealed,
        Flagged,
        Questioned
    };

    struct Cell
    {
		bool isMine = false;
        CellState state = CellState::Covered;
        int adjacentMines = 0;
    };

    class GameModel {
    public:
        void generateBoard();
        void calculateAdjacentMines();
        void revealCell(int row, int col);
        void toggleFlag(int row, int col);
        bool checkWin();
        void gameOver();

        // Getters
        Cell& getCell(int row, int col) { return board[row][col]; }
        int getRows() const { return rows; }
        int getCols() const { return cols; }

    private:
        int rows = 9;
        int cols = 9;
        int mineCount = 10;

        std::vector<std::vector<Cell>> board;
    };
}