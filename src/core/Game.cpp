#include "core/Game.h"
#include <iostream>
#include <string>
#include "states/MenuState.h"
#include "core/AssetManager.h"
#include "core/GameSettings.h"
#include <algorithm>

namespace core {

    Game::Game()
        : m_window(sf::VideoMode({GameConfig::WINDOW_WIDTH, GameConfig::WINDOW_HEIGHT}),
                std::string(GameConfig::WINDOW_TITLE),
                sf::Style::Close | sf::Style::Titlebar) {
        
        if (GameConfig::VSYNC_ENABLED) {
            m_window.setVerticalSyncEnabled(true);
        } else {
            m_window.setFramerateLimit(GameConfig::FPS);
        }

        // Đồng bộ trạng thái tắt âm từ cấu hình đã lưu
        core::AssetManager::getInstance().setMuted(core::GameSettings::getInstance().muted);

        // Khởi tạo và kích hoạt ngay MenuState ban đầu
        m_stateMachine.changeState(std::make_unique<states::MenuState>(m_stateMachine));
        m_stateMachine.applyPendingChanges();
    }

    // chạy vòng lặp chính của trò chơi cho tới khi đóng cửa sổ
    void Game::run() {
        while (m_window.isOpen() && m_isRunning) {
            float dt = m_clock.restart().asSeconds();
            
            // Giới hạn delta time
            dt = std::clamp(dt, 0.0f, 0.1f);

            processEvents();
            update(dt);

            if (m_stateMachine.isEmpty()) {
                m_window.close();
                m_isRunning = false;
                break;
            }

            render();
        }
    }

    // đọc các sự kiện từ cửa sổ và chuyển cho trạng thái hiện tại
    void Game::processEvents() {
        while (const auto event = m_window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                m_window.close();
                m_isRunning = false;
                return;
            }

            m_stateMachine.handleInput(*event);
        }
    }

    // cập nhật trạng thái hiện tại và áp dụng chuyển màn hình ở cuối khung hình
    void Game::update(float dt) {
        m_stateMachine.update(dt);
        m_stateMachine.applyPendingChanges();
    }

    // xóa màn hình và vẽ lại trạng thái hiện tại
    void Game::render() {
        m_window.clear(sf::Color(113, 197, 207));
        m_stateMachine.render(m_window);
        m_window.display();
    }

} 
