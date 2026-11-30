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
        view.drawBoard(model);
        view.drawResetButton(model, controller.isMouseHeld(view, model), controller.isResetButtonHeld(view));
        view.drawStatistics(model);
        view.drawTimer(model);
        view.drawDifficulty(model);
        view.drawTotalMines(model);
        view.drawExplosionParticles(model);
    }

    void GameManager::shutdown() {
        view.unloadTextures();
    }

    void GameManager::resizeWindow() {
        SetWindowSize(view.leftMargin + model.getCols() * view.cellSize + view.rightMargin, view.topMargin + model.getRows() * view.cellSize + view.bottomMargin);
    }
}