#pragma once
#include "game_model.hpp"
#include "game_view.hpp"
#include "game_controller.hpp"

namespace Minesweeper {
    class GameManager {
    public:
        void init();
        void update();
        void draw();
        void shutdown();
        void resizeWindow();
        void changeScale();

    private:
        GameModel model;
        GameView view;
        GameController controller;
        float scale = 1.0f;
        Music bgMusic;
        Sound winSound;
        Sound revealSound;
        Sound flagSound;
        Sound cancelSound;
        Sound mineSound;
        Sound ButtonUISound;
    };
}