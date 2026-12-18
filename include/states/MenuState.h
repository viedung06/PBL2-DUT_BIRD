#ifndef MENU_STATE_HPP
#define MENU_STATE_HPP

#include "states/GameState.h"
#include "ui/Button.h"
#include <SFML/Graphics.hpp>
#include <optional>

namespace states {

class StateMachine;

class MenuState : public GameState {
public:
    explicit MenuState(StateMachine& stateMachine, int highScore = 0);
    ~MenuState() override = default;

    void enter() override;
    void exit() override;

    void handleInput(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderTarget& target) override;

private:
    void refreshTexts();
    void updateAudioButtonLabel();
    void updateBackgroundSprite();


    StateMachine& m_stateMachine;
    int m_highScore{0};
    float m_birdBobTimer{0.0f};

    std::optional<sf::Text> m_titleText;
    std::optional<sf::Text> m_difficultyText;
    std::optional<sf::Text> m_giftSkinText;
    std::optional<sf::Text> m_backgroundText;
    std::optional<sf::Text> m_tipText;

    ui::Button m_playButton;
    ui::Button m_leaderboardButton;
    ui::Button m_audioButton;
    sf::Vector2f m_mousePos;

    std::optional<sf::Sprite> m_bgSprite;
    std::optional<sf::Sprite> m_birdSprite;
};

} // namespace states

#endif // MENU_STATE_HPP
