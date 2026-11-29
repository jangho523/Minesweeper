#include "game_manager.hpp"

namespace Minesweeper {
    void GameManager::init() {
        model.generateBoard();
        model.calculateAdjacentMines();
        view.loadTextures();
    }

    void GameManager::update() {
        controller.handleInput(view, model);

    }

    void GameManager::draw() {
        view.drawBoard(model);
    }

    void GameManager::shutdown() {
        view.unloadTextures();
    }
}