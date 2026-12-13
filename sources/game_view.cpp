#include "game_view.hpp"
#include <algorithm>

namespace Minesweeper {
    void GameView::loadTextures()
    {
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
        titleFont = LoadFontEx("resources/LilitaOne-Regular.ttf", 96, nullptr, 0);

        //SetTextureFilter(titleFont.texture, TEXTURE_FILTER_BILINEAR);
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

    void GameView::drawCell(int row, int col, GameModel& model)
    {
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

        if (row == pressedRow &&
            col == pressedCol &&
            texture.id == covered.id)
        {
            texture = revealed;
        }

        DrawTextureEx(texture, { (float)(leftMargin + col * cellSize), (float)(boardY + topMargin + row * cellSize) }, 0, cellSize / 16.0f, WHITE);

        
    }

    void GameView::drawBoard(GameModel& model)
    {
        for (int row = 0; row < model.getRows(); ++row) {
            for (int col = 0; col < model.getCols(); ++col) {
                drawCell(row, col, model);
            }
        }
    }

    void GameView::drawResetButton(GameModel& model, bool isPressed, bool isResetButtonHeld)
    {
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

        DrawTextureEx(resetTexture[index], { (float)(width - resetSize) / 2, (float)resetY + topMargin }, 0, resetSize / (float)resetTexture[index].width, WHITE);
    }

    void GameView::drawStatistics(GameModel& model)
    {
        if (model.getGameState() == GameState::Playing)
            return;

        const char* title = model.getGameState() == GameState::Won
            ? "YOU WIN!" : "GAME OVER";

        float x = leftMargin + model.getCols() * cellSize / 2.0f;
        float y = boardY + topMargin + model.getRows() * cellSize / 2.0f;

        // Background
        DrawRectangleRounded(
            { x - 120, y - 60, 240, 120 },
            0.2f, 8, Fade(BLACK, 0.7f));

        // Game Over / Win
        Vector2 titleSize = MeasureTextEx(titleFont, title, 32, 1);

        DrawTextEx(titleFont, title,
            { x - titleSize.x / 2, y - 48 },
            32, 1, GetColor(0xF7E5ACFF));

        // Statistics
        DrawTextEx(titleFont, TextFormat("Left Clicks: %d", model.getLeftClicks()),
            { x - 95, y }, 20, 1, WHITE);

        DrawTextEx(titleFont, TextFormat("Right Clicks: %d", model.getRightClicks()),
            { x - 95, y + 28 }, 20, 1, WHITE);
    }

    void GameView::drawTimer(GameModel& model)
    {
        float resetX = (width - resetSize) / 2.0f;
        float clockX = resetX + resetSize + 20;

        DrawTextureEx(clock, { clockX, (float)(timerY + 10 + topMargin) }, 0, cellSize / 32.0f, WHITE);

        DrawTextEx(titleFont, TextFormat("%.2f", model.getTimer()),
            { clockX + 35, (float)(mineCountY + 3 + topMargin) },
            30, 1, BLACK);
    }

    void GameView::drawDifficulty(GameModel& model)
    {
        DrawRectangleRounded({ (float)difficultyX, (float)difficultyY + topMargin, (float)difficultySizeX, (float)difficultySizeY }, 0.2f, 8, GetColor(0xF7E5ACFF));

        switch (model.getGameDifficulty()) {
        case GameDifficulty::Easy:
            DrawTextEx(titleFont, "Easy",
                { (float)(difficultyTextOffsetX), (float)(difficultyTextOffsetY + topMargin) },
                23, 1, BLACK);
            break;
        case GameDifficulty::Normal:
            DrawTextEx(titleFont, "Normal",
                { (float)(difficultyTextOffsetX - 10), (float)(difficultyTextOffsetY + topMargin) },
                23, 1, BLACK);
            break;
        case GameDifficulty::Hard:
            DrawTextEx(titleFont, "Hard",
                { (float)(difficultyTextOffsetX), (float)(difficultyTextOffsetY + topMargin) },
                23, 1, BLACK);
            break;
        }
    }

    void GameView::drawTotalMines(GameModel& model)
    {
        float resetX = (width - resetSize) / 2.0f;

        float mineX = resetX - 120;
        float flagX = resetX - 55;

        DrawTextureEx(mineResult, { mineX, (float)(mineCountY + topMargin) }, 0, cellSize / 16.0f, WHITE);

        DrawTextEx(titleFont, TextFormat("%d", model.getMineCount()),
            { mineX + 34, (float)(mineCountTextY + topMargin) },
            20, 1, DARKGRAY);

        DrawTextureEx(flagged, { flagX, (float)(mineCountY + topMargin) }, 0, cellSize / 16.0f, WHITE);

        DrawTextEx(titleFont, TextFormat("%d", model.getFlagCount()),
            { flagX + 34, (float)(mineCountTextY + topMargin) },
            20, 1, DARKGRAY);
    }

    void GameView::drawExplosionParticle(GameModel& model)
    {
        if (model.getIsMineExploded())
        {
            explosionTimer += GetFrameTime() * 20;

            if (explosionTimer >= 8)
            {
                explosionTimer = 0.0f;
                model.setIsMineExploded(false);
                return;
            }

            DrawTextureEx(explosionParticle[(int)explosionTimer], { (float)(leftMargin + model.getExplodedCol() * cellSize - cellSize), (float)(boardY + topMargin + model.getExplodedRow() * cellSize - cellSize) }, 0, cellSize / 16.0f, WHITE);}
    }

    void GameView::drawConfettiParticle(GameModel& model)
    {
        for (Confetti& particle : confetti)
        {
            DrawRectangleV(particle.position, { particle.size, particle.size }, particle.colour);
        }
    }

    void GameView::unloadTextures()
    {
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
        UnloadFont(titleFont);
    }

    void GameView::createConfetti()
    {
        Color colours[] = { RED, ORANGE, YELLOW, GREEN, BLUE, DARKBLUE, PURPLE, PINK };

        for (int i = 0; i < 100; ++i)
        {
            confetti[i].position = { (float)GetRandomValue(0, width), -20};

            confetti[i].velocity = {(float)GetRandomValue(-150, 150), (float)GetRandomValue(0, 300)};

            confetti[i].size = (float)GetRandomValue(4, 8);
            confetti[i].colour = colours[GetRandomValue(0, 7)];
        }
    }

    void GameView::updateConfetti(float deltatime)
    {
        for (Confetti& particle : confetti)
        {
            particle.velocity.y += 200 * deltatime; // Gravity

            particle.position.x += particle.velocity.x * deltatime;
            particle.position.y += particle.velocity.y * deltatime;
        }
    }

    void GameView::drawTitle()
    {
        float fontSize = 50.0f;
        float spacing = 1.0f;
        float authorSize = 18.0f;

        Vector2 textSize = MeasureTextEx(titleFont, "MINESWEEPER", fontSize, spacing);
        Vector2 position = { width / 2.0f, 10.0f + topMargin };
        Vector2 origin = { textSize.x / 2.0f, 0 };
        Vector2 authorTextSize = MeasureTextEx(titleFont, "by Sonstar", authorSize, 1.0f);
        Vector2 authorPosition = { position.x + textSize.x / 2.0f - authorTextSize.x, position.y + textSize.y };

        // Shadow
        DrawTextPro(titleFont, "MINESWEEPER", { position.x + 3, position.y + 4 },origin, 0, fontSize, spacing, GetColor(0x76518FFF));

        // Main text
        DrawTextPro(titleFont, "MINESWEEPER", position, origin, 0, fontSize, spacing, GetColor(0xF7E5ACFF));

        // By Sonstar
        DrawTextPro(titleFont, "by Sonstar", authorPosition, { 0, 0 }, 0, authorSize, 1.0f, DARKGRAY);
    }

    void GameView::drawScaleButton(float scale)
    {
        DrawRectangleRounded({(float)scaleX, (float)(scaleY + topMargin), (float)scaleSizeX, (float)scaleSizeY }, 0.2f, 8, GetColor(0xE8D4EFFF));
        DrawTextEx(titleFont, TextFormat("%.0f%%", scale * 100), { (float)(scaleX + 16), (float)(scaleY + topMargin + 4) },23, 1, BLACK);
    }

    void GameView::createCellFragments(int row, int col)
    {
        float x = leftMargin + col * cellSize;
        float y = boardY + topMargin + row * cellSize;

        for (int i = 0; i < 6; i++)
        {
            CellFragment fragment;
            Color colours[] = { PURPLE, VIOLET, DARKPURPLE, WHITE };

            fragment.position = { x + GetRandomValue(0, cellSize), y + GetRandomValue(0, cellSize) };
            fragment.velocity = {(float)GetRandomValue(-120, 120), (float)GetRandomValue(-180, -40)};
            fragment.size = GetRandomValue(5, 7);
            fragment.lifetime = 1.f;
            fragment.colour = colours[GetRandomValue(0,4)];

            cellFragments.push_back(fragment);
        }
    }

    void GameView::updateCellFragments(float deltaTime)
    {
        for (auto& fragment : cellFragments)
        {
            fragment.velocity.y += 600.0f * deltaTime;
            fragment.position.x += fragment.velocity.x * deltaTime;
            fragment.position.y += fragment.velocity.y * deltaTime;
            fragment.lifetime -= deltaTime;
        }

        for (int i = (int)cellFragments.size() - 1; i >= 0; i--)
        {
            if (cellFragments[i].lifetime <= 0.0f)
            {
                cellFragments.erase(cellFragments.begin() + i);
            }
        }
    }

    void GameView::drawCellFragments()
    {
        for (const auto& fragment : cellFragments)
        {
            float alpha = fragment.lifetime / 0.5f;
            if (alpha > 1.0f)
            {
                alpha = 1.0f;
            }
            DrawRectangleV(fragment.position, { fragment.size, fragment.size }, Fade(fragment.colour, alpha));
        }
    }
}