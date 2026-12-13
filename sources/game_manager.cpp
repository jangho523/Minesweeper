#include "game_manager.hpp"

namespace Minesweeper {
    void GameManager::init() {
        model.reset();
        view.loadTextures();
        resizeWindow();

        InitAudioDevice();

        bgMusic = LoadMusicStream("resources/Groovy booty.ogg");
        winSound = LoadSound("resources/congrats.wav");

        bgMusic.looping = true;
        SetMusicVolume(bgMusic, 0.25f);
        PlayMusicStream(bgMusic);
    }

    void GameManager::update() {
        GameDifficulty oldDifficulty = model.getGameDifficulty();
        GameState oldState = model.getGameState();
        UpdateMusicStream(bgMusic);

        controller.handleInput(view, model);
        
        model.updateTimer(GetFrameTime());

        if (oldDifficulty != model.getGameDifficulty())
        {
            resizeWindow();
        }

        if (oldState != GameState::Won && model.getGameState() == GameState::Won)
        {
            view.createConfetti();
            PlaySound(winSound);
        }

        if (model.getGameState() == GameState::Won)
        {
            view.updateConfetti(GetFrameTime());
        }

        if (controller.getScaleClicked())
        {
            changeScale();
            controller.setScaleClicked(false);
        }
    }

    void GameManager::draw() {

        Camera2D camera = { 0 };
        camera.zoom = scale;

        if (model.getIsMineExploded())
        {
            camera.offset = {(float)GetRandomValue(-4, 4), (float)GetRandomValue(-4, 4)};
        }

        BeginMode2D(camera);

        view.drawBoard(model);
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
            scale = 1.0f;

        resizeWindow();
    }
}