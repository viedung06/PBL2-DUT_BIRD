#ifndef PAUSE_STATE_HPP
#define PAUSE_STATE_HPP

#include "states/GameState.h"
#include "ui/Button.h"
#include <SFML/Graphics.hpp>
#include <optional>

namespace states {

class StateMachine;

class PauseState : public GameState {
public:
    explicit PauseState(StateMachine& stateMachine);
    ~PauseState() override = default;

    void enter() override;
    void exit() override;

    void handleInput(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderTarget& target) override;

private:
    void updateAudioButtonLabel();


    StateMachine& m_stateMachine;

    sf::RectangleShape m_overlay;
    std::optional<sf::Text> m_pauseText;

    ui::Button m_resumeButton;
    ui::Button m_audioButton;
    ui::Button m_leaderboardButton;
    ui::Button m_menuButton;
    sf::Vector2f m_mousePos;
};

} // namespace states

#endif // PAUSE_STATE_HPP
