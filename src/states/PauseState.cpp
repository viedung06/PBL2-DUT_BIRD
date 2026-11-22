#include "states/PauseState.hpp"
#include "states/MenuState.hpp"
#include "states/LeaderboardState.hpp"
#include "states/StateMachine.hpp"
#include "core/GameConfig.hpp"
#include "core/AssetManager.hpp"
#include "core/GameSettings.hpp"

namespace states {

PauseState::PauseState(StateMachine& stateMachine)
    : m_stateMachine(stateMachine) {
    m_overlay.setSize({static_cast<float>(GameConfig::WINDOW_WIDTH), static_cast<float>(GameConfig::WINDOW_HEIGHT)});
    m_overlay.setFillColor(sf::Color(0, 0, 0, 160));
}

void PauseState::updateAudioButtonLabel() {
    bool isMuted = core::AssetManager::getInstance().isMuted();
    m_audioButton.setLabel(isMuted ? "SOUND: OFF" : "SOUND: ON");
}

void PauseState::enter() {
    const sf::Font& font = core::AssetManager::getInstance().getFont("main");

    // Title
    m_pauseText.emplace(font, "PAUSED", 40);
    m_pauseText->setFillColor(sf::Color::White);
    m_pauseText->setOutlineThickness(2.0f);
    m_pauseText->setOutlineColor(sf::Color::Black);
    auto pb = m_pauseText->getLocalBounds();
    m_pauseText->setOrigin({pb.position.x + pb.size.x / 2.0f, pb.position.y + pb.size.y / 2.0f});
    m_pauseText->setPosition({static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 150.0f});

    // Nút RESUME
    m_resumeButton = ui::Button(font, "RESUME", {static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 240.0f}, {210.0f, 46.0f}, 20);
    m_resumeButton.setCallback([this]() {
        core::AssetManager::getInstance().playSound("click");
        m_stateMachine.popState();
    });

    // Nút Bật / Tắt âm thanh
    m_audioButton = ui::Button(font, "SOUND: ON", {static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 300.0f}, {210.0f, 46.0f}, 19);
    m_audioButton.setCallback([this]() {
        core::AssetManager::getInstance().toggleMute();
        core::GameSettings::getInstance().muted = core::AssetManager::getInstance().isMuted();
        core::GameSettings::getInstance().save();
        updateAudioButtonLabel();
        if (!core::AssetManager::getInstance().isMuted()) {
            core::AssetManager::getInstance().playSound("click");
        }
    });
    updateAudioButtonLabel();

    // Nút LEADERBOARD
    m_leaderboardButton = ui::Button(font, "LEADERBOARD", {static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 360.0f}, {210.0f, 46.0f}, 19);
    m_leaderboardButton.setCallback([this]() {
        core::AssetManager::getInstance().playSound("click");
        m_stateMachine.changeState(std::make_unique<LeaderboardState>(m_stateMachine));
    });

    // Nút MENU
    m_menuButton = ui::Button(font, "MENU", {static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 420.0f}, {210.0f, 46.0f}, 20);
    m_menuButton.setCallback([this]() {
        core::AssetManager::getInstance().playSound("click");
        m_stateMachine.changeState(std::make_unique<MenuState>(m_stateMachine));
    });
}

void PauseState::exit() {
}

void PauseState::handleInput(const sf::Event& event) {
    if (const auto* mouseMoved = event.getIf<sf::Event::MouseMoved>()) {
        m_mousePos = {static_cast<float>(mouseMoved->position.x), static_cast<float>(mouseMoved->position.y)};
    }

    if (m_resumeButton.handleEvent(event, m_mousePos)) return;
    if (m_audioButton.handleEvent(event, m_mousePos)) return;
    if (m_leaderboardButton.handleEvent(event, m_mousePos)) return;
    if (m_menuButton.handleEvent(event, m_mousePos)) return;

    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>()) {
        if (keyPressed->code == sf::Keyboard::Key::P || keyPressed->code == sf::Keyboard::Key::Space) {
            core::AssetManager::getInstance().playSound("click");
            m_stateMachine.popState();
        } else if (keyPressed->code == sf::Keyboard::Key::S || keyPressed->code == sf::Keyboard::Key::M) {
            // Phím S / M: Bật / Tắt âm thanh
            core::AssetManager::getInstance().toggleMute();
            core::GameSettings::getInstance().muted = core::AssetManager::getInstance().isMuted();
            core::GameSettings::getInstance().save();
            updateAudioButtonLabel();
            if (!core::AssetManager::getInstance().isMuted()) {
                core::AssetManager::getInstance().playSound("click");
            }
        } else if (keyPressed->code == sf::Keyboard::Key::L) {
            core::AssetManager::getInstance().playSound("click");
            m_stateMachine.changeState(std::make_unique<LeaderboardState>(m_stateMachine));
        } else if (keyPressed->code == sf::Keyboard::Key::Escape) {
            core::AssetManager::getInstance().playSound("click");
            m_stateMachine.changeState(std::make_unique<MenuState>(m_stateMachine));
        }
    }
}

void PauseState::update(float /*dt*/) {
    m_resumeButton.update(m_mousePos);
    m_audioButton.update(m_mousePos);
    m_leaderboardButton.update(m_mousePos);
    m_menuButton.update(m_mousePos);
}

void PauseState::render(sf::RenderTarget& target) {
    target.draw(m_overlay);

    if (m_pauseText.has_value()) target.draw(*m_pauseText);

    m_resumeButton.render(target);
    m_audioButton.render(target);
    m_leaderboardButton.render(target);
    m_menuButton.render(target);
}

} // namespace states
