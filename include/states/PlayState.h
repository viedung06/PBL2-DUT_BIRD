#ifndef PLAY_STATE_HPP
#define PLAY_STATE_HPP

#include "states/GameState.h"
#include "entities/Bird.h"
#include "entities/Ground.h"
#include "systems/PipeSpawn.h"
#include "systems/PowerUp.h"
#include "systems/ScoreSystem.h"
#include "ui/Button.h"
#include <SFML/Graphics.hpp>
#include <optional>

namespace states {

class StateMachine;

class PlayState : public GameState {
public:
    explicit PlayState(StateMachine& stateMachine);
    ~PlayState() override = default;

    void enter() override;
    void exit() override;

    void handleInput(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderTarget& target) override;

    void resetGame();

private:
    StateMachine& m_stateMachine;

    // Thực thể & hệ thống
    entities::Bird m_bird;
    entities::Ground m_ground;
    systems::PipeSpawnerSystem m_pipeSpawner;
    systems::PowerUpSystem m_powerUpSystem;
    systems::ScoreSystem m_scoreSystem;

    float m_flashAlpha{0.0f};
    float m_deathDelayTimer{0.0f};
    bool m_hasPlayedHitSound{false};
    bool m_hasPlayedDieSound{false};

    // Parallax background
    float m_bgOffset{0.0f};
    std::optional<sf::Sprite> m_bgSprite;
    std::optional<sf::RectangleShape> m_flashShape;

    // UI Score HUD
    std::optional<sf::Text> m_scoreText;
    std::optional<sf::Text> m_difficultyHudText;
    ui::Button m_pauseButton;
    sf::Vector2f m_mousePos;
};

} // namespace states

#endif // PLAY_STATE_HPP
