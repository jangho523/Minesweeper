#include "game_manager.hpp"

namespace Minesweeper {
    void GameManager::init() {
        model.reset();
        view.loadTextures();
    }

    void GameManager::update() {
        controller.handleInput(view, model);
        model.updateTimer(GetFrameTime());
    }

    void GameManager::draw() {
        view.drawBoard(model);
        view.drawResetButton(model, controller.isMouseHeld(view, model), controller.isResetButtonHeld(view));
        view.drawStatistics(model);
        view.drawTimer(model);
    }

    void GameManager::shutdown() {
        view.unloadTextures();
    }
}