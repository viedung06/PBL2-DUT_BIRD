#pragma once

#include <SFML/Graphics.hpp>
#include "GameConfig.h"
#include "states/StateMachine.h"
#include <cmath>
namespace core {

class Game {
    public:
        Game();
        ~Game() = default;

        // Ngăn chặn copy để bảo toàn tài nguyên window và context
        Game(const Game&) = delete;
        Game& operator=(const Game&) = delete;

        // Vòng lặp chính của trò chơi
        void run();

    private:
        void processEvents();
        void update(float dt);
        void render();


        sf::RenderWindow m_window;
        sf::Clock m_clock;
        bool m_isRunning{true};

        states::StateMachine m_stateMachine;
};

} // namespace core