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

    enum class GameDifficulty {
        Easy,
        Normal,
        Hard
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
        void updateTimer(float deltaTime);
        void changeDifficulty();
        void zeroCascade(int row, int col);
        void openNeighbor(int row, int col);
        void chording(int row, int col);

        // Getters
        GameState getGameState() { return gameState; }
        GameDifficulty getGameDifficulty() { return gameDifficulty; }
        Cell& getCell(int row, int col) { return board[row][col]; }
        int getRows() { return rows; }
        int getCols() { return cols; }
        int getLeftClicks() { return leftClicks; }
        int getRightClicks() { return rightClicks; }
		int getMineCount() { return mineCount; }
		int getFlagCount() { return flagCount; }
        float getTimer() { return timer; }
		bool getIsMineExploded() { return isMineExploded; }
        int getExplodedRow() { return explodedRow; }
        int getExplodedCol() { return explodedCol; }

        // Setters
		void setIsMineExploded(bool value) { isMineExploded = value; }

    private:
        GameState gameState = GameState::Playing;
        GameDifficulty gameDifficulty = GameDifficulty::Easy;
        int rows = 9;
        int cols = 9;
        int mineCount = 10;
		int flagCount = 0;
        bool isFirstClick = true;
        int leftClicks = 0;
        int rightClicks = 0;
        float timer = 0.0f;
        bool isMineExploded = false;
        int explodedRow = -1;
        int explodedCol = -1;

        std::vector<std::vector<Cell>> board;
    };
}