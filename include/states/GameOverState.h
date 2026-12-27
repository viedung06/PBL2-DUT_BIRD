#ifndef GAME_OVER_STATE_HPP
#define GAME_OVER_STATE_HPP

#include "states/GameState.h"
#include "ui/Button.h"
#include <SFML/Graphics.hpp>
#include <optional>
#include <string>

namespace states {

class StateMachine;
// statechine, con trỏ unique_ptr, hằng con trỏ, con trỏ hằng

enum class MedalType {
    None,
    Bronze,
    Silver,
    Gold,
    Platinum
};

class GameOverState : public GameState {
public:
    GameOverState(StateMachine& stateMachine, int score, int highScore);
    ~GameOverState() override = default;

    void enter() override;

    void handleInput(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderTarget& target) override;

private:
    void initMedalVisuals(const sf::Font& font);


    StateMachine& m_stateMachine;
    int m_score{0};
    int m_highScore{0};
    bool m_isNewHighScore{false};
    float m_newBadgeTimer{0.0f};

    MedalType m_medalType{MedalType::None};

    // UI Texts
    std::optional<sf::Text> m_gameOverText;
    std::optional<sf::Text> m_difficultyText;
    std::optional<sf::Text> m_scoreLabel;
    std::optional<sf::Text> m_scoreValue;
    std::optional<sf::Text> m_bestLabel;
    std::optional<sf::Text> m_bestValue;
    std::optional<sf::Text> m_newRecordBadge;

    // Medal UI
    std::optional<sf::Text> m_medalLabel;
    std::optional<sf::Text> m_medalNameText;
    sf::CircleShape m_medalOuterCircle;
    sf::CircleShape m_medalInnerCircle;
    std::optional<sf::Text> m_medalSymbol;

    // Buttons
    ui::Button m_restartButton;
    ui::Button m_menuButton;
    ui::Button m_leaderboardButton;
    sf::Vector2f m_mousePos;

    std::optional<sf::Sprite> m_bgSprite;
    std::optional<sf::Sprite> m_panelSprite;
};

} // namespace states

#endif // GAME_OVER_STATE_HPP
