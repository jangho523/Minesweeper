#pragma once
#include <vector>

namespace Minesweeper {
    enum class GameState {
        Playing,
        Won,
        Lost
    };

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
        bool isExploded = false;
        bool isWrongFlagged = false;
    };

    class GameModel {
    public:
        void generateBoard();
        void calculateAdjacentMines();
        void revealCell(int row, int col);
        void toggleFlag(int row, int col);
        void checkWin();
        void gameOver();
        void replaceMine(int row, int col);
        void reset();

        // Getters
        Cell& getCell(int row, int col) { return board[row][col]; }
        int getRows() { return rows; }
        int getCols() { return cols; }
        GameState getGameState() { return gameState; }
        int getLeftClicks() { return leftClicks; }
        int getRightClicks() { return rightClicks; }

    private:
        GameState gameState = GameState::Playing;
        int rows = 9;
        int cols = 9;
        int mineCount = 10;
        bool isFirstClick = true;
        int leftClicks = 0;
        int rightClicks = 0;

        std::vector<std::vector<Cell>> board;
    };
}