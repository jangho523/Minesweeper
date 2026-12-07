#include "game_model.hpp"
#include "raylib.h"

namespace Minesweeper {
	void GameModel::generateBoard()
    {
		board.assign(rows, std::vector<Cell>(cols));
		
        int placedMines = 0;

        while (placedMines < mineCount) {
            int row = GetRandomValue(0, rows - 1);
            int col = GetRandomValue(0, cols - 1);

            if (!board[row][col].isMine)
            {
                board[row][col].isMine = true;
                ++placedMines;
            }
        }
	}

    void GameModel::calculateAdjacentMines()
    {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                board[i][j].adjacentMines = 0;

                // Top Left
                if (i > 0 && j > 0 && board[i - 1][j - 1].isMine)
                {
                    ++board[i][j].adjacentMines;
                }

                // Top
                if (i > 0 && board[i - 1][j].isMine)
                {
                    ++board[i][j].adjacentMines;
                }

                // Top Right
                if (i > 0 && j < cols - 1 && board[i - 1][j + 1].isMine)
                {
                    ++board[i][j].adjacentMines;
                }

                // Left
                if (j > 0 && board[i][j - 1].isMine)
                {
                    ++board[i][j].adjacentMines;
                }

                // Right
                if (j < cols - 1 && board[i][j + 1].isMine)
                {
                    ++board[i][j].adjacentMines;
                }

                // Bottom Left
                if (i < rows - 1 && j > 0 && board[i + 1][j - 1].isMine)
                {
                    ++board[i][j].adjacentMines;
                }

                // Bottom
                if (i < rows - 1 && board[i + 1][j].isMine)
                {
                    ++board[i][j].adjacentMines;
                }

                // Bottom Right
                if (i < rows - 1 && j < cols - 1 && board[i + 1][j + 1].isMine)
                {
                    ++board[i][j].adjacentMines;
                }
            }
        }
    }

    void GameModel::revealCell(int row, int col)
    {
        if (gameState == GameState::Playing)
        {
            if (board[row][col].state == CellState::Covered || board[row][col].state == CellState::Questioned)
            {
                if (isFirstClick)
                {
                    if (board[row][col].isMine)
                    {
                        replaceMine(row, col);
                    }

                    isFirstClick = false;
                }

                ++leftClicks;
                board[row][col].state = CellState::Revealed;

                // Game over
                if (board[row][col].isMine)
                {
					isMineExploded = true;
                    board[row][col].isExploded = true;
                    explodedRow = row;
                    explodedCol = col;
                    gameOver();
                }
                else
                {
                    zeroCascade(row, col);
                    checkWin();
                }
            }
        }
    }

    void GameModel::toggleFlag(int row, int col)
    {
        if (gameState == GameState::Playing)
        {
            if (board[row][col].state == CellState::Covered)
            {
                board[row][col].state = CellState::Flagged;
                ++flagCount;
            }
            else if (board[row][col].state == CellState::Flagged)
            {
                board[row][col].state = CellState::Questioned;
                --flagCount;
            }
            else if (board[row][col].state == CellState::Questioned)
            {
                board[row][col].state = CellState::Covered;
            }
            ++rightClicks;
        }
    }

    void GameModel::checkWin()
    {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (board[i][j].state != CellState::Revealed && !board[i][j].isMine)
                {
                    return;
                }
            }
        }

        gameState = GameState::Won;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (board[i][j].isMine)
                {
                    board[i][j].state = CellState::Flagged;
                }
            }
        }
    }

    void GameModel::gameOver()
    {
        gameState = GameState::Lost;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (board[i][j].isMine && board[i][j].state != CellState::Flagged)
                {
                    board[i][j].state = CellState::Revealed;
                }

                if (!board[i][j].isMine && board[i][j].state == CellState::Flagged)
                {
                    board[i][j].isWrongFlagged = true;
                }
            }
        }
    }

    void GameModel::replaceMine(int row, int col)
    {
        bool hasReplaced = false;

        while (!hasReplaced) {
            int newRow = GetRandomValue(0, rows - 1);
            int newCol = GetRandomValue(0, cols - 1);

            if (!board[newRow][newCol].isMine)
            {
                board[newRow][newCol].isMine = true;
                board[row][col].isMine = false;
                calculateAdjacentMines();
                hasReplaced = true;
            }
        }

    }

    void GameModel::reset()
    {
        gameState = GameState::Playing;
        isFirstClick = true;
        leftClicks = 0;
        rightClicks = 0;
        flagCount = 0;
        timer = 0.f;
        explodedRow = -1;
        explodedCol = -1;
        isMineExploded = false;

        generateBoard();
        calculateAdjacentMines();
    }

    void GameModel::updateTimer(float deltaTime)
    {
        if (!isFirstClick && gameState == GameState::Playing)
        {
            timer += deltaTime;
        }
    }

    void GameModel::changeDifficulty()
    {
        if (gameDifficulty == GameDifficulty::Easy)
        {
            gameDifficulty = GameDifficulty::Normal;
            rows = 16;
            cols = 16;
            mineCount = 40;
            reset();
        }
        else if (gameDifficulty == GameDifficulty::Normal)
        {
            gameDifficulty = GameDifficulty::Hard;
            rows = 16;
            cols = 30;
            mineCount = 99;
            reset();
        }
        else if (gameDifficulty == GameDifficulty::Hard)
        {
            gameDifficulty = GameDifficulty::Easy;
            rows = 9;
            cols = 9;
            mineCount = 10;
            reset();
        }
    }

    void GameModel::zeroCascade(int row, int col)
    {
        if (board[row][col].adjacentMines == 0)
        {
            for (int i = row - 1; i <= row + 1; ++i)
            {
                for (int j = col - 1; j <= col + 1; ++j)
                {
                    openNeighbor(i,j);
                }
            }
        }
    }

    void GameModel::openNeighbor(int row, int col)
    {
        // boundary check
        if (row >= 0 && col >= 0 && row < rows && col < cols)
        {
            // open only if Covered or Questioned AND if not mine
            if ((board[row][col].state == CellState::Covered || board[row][col].state == CellState::Questioned) && !board[row][col].isMine)
            {
                board[row][col].state = CellState::Revealed;

                if (board[row][col].adjacentMines == 0)
                {
                    zeroCascade(row, col);
                }
            }
        }
    }

    void GameModel::chording(int row, int col)
    {
        if (gameState == GameState::Playing)
        {
            if (board[row][col].state == CellState::Revealed && board[row][col].adjacentMines != 0)
            {
                int count = 0;
                
                // count flag around cell
                for (int i = row - 1; i <= row + 1; ++i)
                {
                    for (int j = col - 1; j <= col + 1; ++j)
                    {
                        if (i >= 0 && j >= 0 && i < rows && j < cols)
                        {
                            if (board[i][j].state == CellState::Flagged)
                            {
                                ++count;
                            }
                        }
                    }
                }

                // Reveal neighbors if flag count matches
                if (count == board[row][col].adjacentMines)
                {
                    for (int i = row - 1; i <= row + 1; ++i)
                    {
                        for (int j = col - 1; j <= col + 1; ++j)
                        {
                            if (i >= 0 && j >= 0 && i < rows && j < cols)
                            {
                                revealCell(i, j);
                            }
                        }
                    }
                }
            }
        }
    }
}