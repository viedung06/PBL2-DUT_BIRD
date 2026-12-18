#ifndef LEADERBOARD_STATE_HPP
#define LEADERBOARD_STATE_HPP

#include "states/GameState.h"
#include "ui/Button.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <optional>

namespace states {

class StateMachine;

class LeaderboardState : public GameState {
public:
    explicit LeaderboardState(StateMachine& stateMachine, int highScore = 0);
    ~LeaderboardState() override = default;

    void enter() override;
    void exit() override;

    void handleInput(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderTarget& target) override;

private:
    void refreshScores();
    void selectTab(size_t index);


    StateMachine& m_stateMachine;
    int m_highScore{0};

    std::optional<sf::Text> m_titleText;
    std::vector<ui::Button> m_tabButtons;
    std::vector<std::string> m_difficultyIds{"easy", "normal", "hard"};
    std::vector<std::string> m_difficultyNames{"EASY", "NORMAL", "HARD"};
    size_t m_currentTabIndex{1}; // Mặc định là 1: NORMAL

    std::vector<sf::Text> m_scoreEntries;
    ui::Button m_backButton;
    sf::Vector2f m_mousePos;

    std::optional<sf::Sprite> m_bgSprite;
    std::optional<sf::Sprite> m_panelSprite;
};

} // namespace states

#endif // LEADERBOARD_STATE_HPP
