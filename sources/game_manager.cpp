#include "game_manager.hpp"

namespace Minesweeper {
    void GameManager::init() {
        model.reset();
        view.loadTextures();
        resizeWindow();
    }

    void GameManager::update() {
        GameDifficulty oldDifficulty = model.getGameDifficulty();
        
        controller.handleInput(view, model);
        
        model.updateTimer(GetFrameTime());

        if (oldDifficulty != model.getGameDifficulty())
        {
            resizeWindow();
        }
    }

    void GameManager::draw() {

        Camera2D camera = { 0 };
        camera.zoom = 1.0f;

        if (model.getIsMineExploded())
        {
            camera.offset = {(float)GetRandomValue(-4, 4), (float)GetRandomValue(-4, 4)};
        }

        BeginMode2D(camera);

        view.drawBoard(model);
        view.drawExplosionParticles(model);

        EndMode2D();

        view.drawResetButton(model, controller.isMouseHeld(view, model), controller.isResetButtonHeld(view));
        view.drawStatistics(model);
        view.drawTimer(model);
        view.drawDifficulty(model);
        view.drawTotalMines(model);
    }

    void GameManager::shutdown() {
        view.unloadTextures();
    }

    void GameManager::resizeWindow() {
        SetWindowSize(view.leftMargin + model.getCols() * view.cellSize + view.rightMargin, view.topMargin + model.getRows() * view.cellSize + view.bottomMargin);
    }
}