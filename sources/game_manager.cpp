#include "game_manager.hpp"

namespace Minesweeper {
    void GameManager::init() {
        model.reset();
        view.loadTextures();
        resizeWindow();

        InitAudioDevice();

        bgMusic = LoadMusicStream("resources/Groovy booty.ogg");
        winSound = LoadSound("resources/congrats.wav");
        revealSound = LoadSound("resources/reveal.wav");
        flagSound = LoadSound("resources/flag.wav");
        cancelSound = LoadSound("resources/cancel.wav");
        mineSound = LoadSound("resources/explosion.mp3");
        ButtonUISound = LoadSound("resources/ButtonUI.wav");
        bgMusic.looping = true;
        SetMusicVolume(bgMusic, 0.25f);
        SetSoundVolume(ButtonUISound, 0.4f);
        SetSoundVolume(mineSound, 0.35f);
        PlayMusicStream(bgMusic);
    }

    void GameManager::update() {
        GameDifficulty oldDifficulty = model.getGameDifficulty();
        GameState oldState = model.getGameState();
        UpdateMusicStream(bgMusic);
        int oldLeftClicks = model.getLeftClicks();
        int oldRightClicks = model.getRightClicks();
        int oldFlagCount = model.getFlagCount();

        // Save revealed cells before input
        int rows = model.getRows();
        int cols = model.getCols();

        std::vector<bool> wasRevealed(rows * cols, false);

        for (int row = 0; row < rows; row++)
        {
            for (int col = 0; col < cols; col++)
            {
                wasRevealed[row * cols + col] =
                    model.getCell(row, col).state == CellState::Revealed;
            }
        }

        // Handle input
        controller.handleInput(view, model);

        // Create fragments for newly revealed cells
        if (rows == model.getRows() && cols == model.getCols())
        {
            for (int row = 0; row < rows; row++)
            {
                for (int col = 0; col < cols; col++)
                {
                    Cell& cell = model.getCell(row, col);

                    if (!wasRevealed[row * cols + col] &&
                        cell.state == CellState::Revealed &&
                        !cell.isMine)
                    {
                        view.createCellFragments(row, col);
                    }
                }
            }
        }

        view.updateCellFragments(GetFrameTime());
        
        // play reveal sound
        if (model.getLeftClicks() > oldLeftClicks && !model.getIsMineExploded())
        {
            PlaySound(revealSound);
        }

        // play flag sound and flag cancel sound
        if (model.getRightClicks() > oldRightClicks)
        {
            if (model.getFlagCount() > oldFlagCount)
            {
                PlaySound(flagSound);
            }
            else
            {
                PlaySound(cancelSound);
            }
        }

        model.updateTimer(GetFrameTime());

        // change difficulty
        if (oldDifficulty != model.getGameDifficulty())
        {
            resizeWindow();
            PlaySound(ButtonUISound);
        }

        // Won : play sound and create confetti
        if (oldState != GameState::Won && model.getGameState() == GameState::Won)
        {
            view.createConfetti();
            PlaySound(winSound);
        }

        // Won : Update confetti
        if (model.getGameState() == GameState::Won)
        {
            view.updateConfetti(GetFrameTime());
        }

        // scale change
        if (controller.getScaleClicked())
        {
            changeScale();
            controller.setScaleClicked(false);
            PlaySound(ButtonUISound);
        }

        // Game over: play sound when mine exploded
        if (model.getIsMineExploded() && oldState != model.getGameState())
        {
            PlaySound(mineSound);
        }

        // play button UI sound
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(GetMousePosition(),
                {
                    (float)(view.width - view.resetSize) / 2,
                    (float)(view.resetY + view.topMargin),
                    (float)view.resetSize,
                    (float)view.resetSize
                }))
        {
            PlaySound(ButtonUISound);
        }
    }

    void GameManager::draw() {

        Camera2D camera = { 0 };
        camera.zoom = scale;

        // screen shake effect
        if (model.getIsMineExploded())
        {
            camera.offset = {(float)GetRandomValue(-4, 4), (float)GetRandomValue(-4, 4)};
        }

        BeginMode2D(camera);

        view.drawBoard(model);
        view.drawCellFragments();
        view.drawExplosionParticle(model);

        EndMode2D();

        camera.offset = { 0, 0 };

        BeginMode2D(camera);

        view.drawTitle();
        view.drawResetButton(model, controller.isMouseHeld(view, model), controller.isResetButtonHeld(view));
        view.drawStatistics(model);
        view.drawTimer(model);
        view.drawDifficulty(model);
        view.drawTotalMines(model);
        view.drawScaleButton(scale);

        // draw confetti
        if (model.getGameState() == GameState::Won)
        {
            view.drawConfettiParticle(model);
        }

        EndMode2D();
    }

    void GameManager::shutdown() {
        view.unloadTextures();
        UnloadMusicStream(bgMusic);
        UnloadSound(winSound);
        UnloadSound(revealSound);
        UnloadSound(flagSound);
        UnloadSound(cancelSound);
        UnloadSound(mineSound);
        UnloadSound(ButtonUISound);
        CloseAudioDevice();
    }

    void GameManager::resizeWindow() {
        view.width = view.leftMargin + model.getCols() * view.cellSize + view.rightMargin;
        int height = view.boardY + view.topMargin + model.getRows() * view.cellSize + view.bottomMargin;

        SetWindowSize(view.width * scale, height * scale);
        SetMouseScale(1.0f / scale, 1.0f / scale);
        view.scaleX = view.width - view.rightMargin - view.scaleSizeX;
    }

    void GameManager::changeScale()
    {
        scale += 0.25f;

        if (scale > 2.0f)
        {
            scale = 1.0f;
        }

        resizeWindow();
    }
}