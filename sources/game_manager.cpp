#include "game_manager.hpp"

namespace Minesweeper {
    void GameManager::init() {
        model.reset();
        view.loadTextures();
        resizeWindow();
    }

    void GameManager::update() {
        GameDifficulty oldDifficulty = model.getGameDifficulty();
        GameState oldState = model.getGameState();

        controller.handleInput(view, model);
        
        model.updateTimer(GetFrameTime());

        if (oldDifficulty != model.getGameDifficulty())
        {
            resizeWindow();
        }

        if (oldState != GameState::Won && model.getGameState() == GameState::Won)
        {
            view.createConfetti();
        }

        if (model.getGameState() == GameState::Won)
        {
            view.updateConfetti(GetFrameTime());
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

        view.drawResetButton(model, controller.isMouseHeld(view, model), controller.isResetButtonHeld(view));
        view.drawStatistics(model);
        view.drawTimer(model);
        view.drawDifficulty(model);
        view.drawTotalMines(model);

        if (model.getGameState() == GameState::Won)
        {
            view.drawConfettiParticle(model);
        }

        EndMode2D();
    }

    void GameManager::shutdown() {
        view.unloadTextures();
    }

    void GameManager::resizeWindow() {
        int width = view.leftMargin + model.getCols() * view.cellSize + view.rightMargin;
        int height = view.topMargin + model.getRows() * view.cellSize + view.bottomMargin;

        SetWindowSize(width * scale, height * scale);
        SetMouseScale(1.0f / scale, 1.0f / scale);
    }
}