#include "states/LeaderboardState.h"
#include "states/MenuState.h"
#include "states/StateMachine.h"
#include "core/GameConfig.h"
#include "core/GameSettings.h"
#include "core/AssetManager.h"
#include "systems/ScoreSystem.h"
#include "ui/UiHelpers.h"

namespace states {

LeaderboardState::LeaderboardState(StateMachine& stateMachine, int highScore)
    : m_stateMachine(stateMachine),
      m_highScore(highScore) {
}

// khởi tạo giao diện bảng xếp hạng và các thẻ độ khó
void LeaderboardState::enter() {
    const sf::Font& font = core::AssetManager::getInstance().getFont("main");

    // Title
    m_titleText.emplace(font, "LEADERBOARD", 32);
    m_titleText->setFillColor(sf::Color(255, 204, 0));
    m_titleText->setOutlineThickness(2.0f);
    m_titleText->setOutlineColor(sf::Color::Black);
    auto titleBounds = m_titleText->getLocalBounds();
    m_titleText->setOrigin({titleBounds.position.x + titleBounds.size.x / 2.0f, titleBounds.position.y + titleBounds.size.y / 2.0f});
    m_titleText->setPosition({static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 45.0f});

    // 3 Tabs: EASY, NORMAL, HARD
    m_tabButtons.clear();
    float tabWidth = 95.0f;
    float tabHeight = 35.0f;
    float startX = (GameConfig::WINDOW_WIDTH - (tabWidth * 3.0f + 20.0f)) / 2.0f + tabWidth / 2.0f;
    float tabY = 95.0f;

    for (size_t i = 0; i < m_difficultyNames.size(); ++i) {
        ui::Button tabBtn(font, m_difficultyNames[i], {startX + i * (tabWidth + 10.0f), tabY}, {tabWidth, tabHeight}, 16);
        tabBtn.setCallback([this, i]() {
            core::AssetManager::getInstance().playSound("click");
            selectTab(i);
        });
        m_tabButtons.push_back(std::move(tabBtn));
    }

    // Nút BACK
    m_backButton = ui::Button(font, "BACK", {static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 595.0f}, {160.0f, 42.0f}, 18);
    m_backButton.setCallback([this]() {
        core::AssetManager::getInstance().playSound("click");
        m_stateMachine.changeState(std::make_unique<MenuState>(m_stateMachine, m_highScore));
    });

    // Cache sprites
    m_bgSprite.emplace(ui::makeBackgroundSprite(core::GameSettings::getInstance().backgroundTheme, static_cast<float>(GameConfig::WINDOW_HEIGHT)));

    const sf::Texture& panelTex = core::AssetManager::getInstance().getTexture("ui.board_panel");
    m_panelSprite.emplace(panelTex);
    m_panelSprite->setScale({1.75f, 3.4f});
    m_panelSprite->setPosition({30.0f, 115.0f});

    selectTab(1); // Mặc định: NORMAL
}

// dọn dẹp khi rời màn hình bảng xếp hạng
void LeaderboardState::exit() {
}

// chuyển sang thẻ độ khó theo chỉ số và làm mới danh sách điểm
void LeaderboardState::selectTab(size_t index) {
    if (index >= m_difficultyIds.size()) return;
    m_currentTabIndex = index;
    refreshScores();
}

// đọc và tạo danh sách dòng chữ cho mười điểm cao nhất của thẻ hiện tại
void LeaderboardState::refreshScores() {
    const sf::Font& font = core::AssetManager::getInstance().getFont("main");
    m_scoreEntries.clear();

    const std::string& diffId = m_difficultyIds[m_currentTabIndex];
    auto topScores = systems::ScoreSystem::getTop10ForDifficulty(diffId);

    float startY = 145.0f;
    for (size_t i = 0; i < 10; ++i) {
        std::string rankStr = (i < 9 ? " " : "") + std::to_string(i + 1) + ".   ";
        std::string scoreStr = (i < topScores.size()) ? (std::to_string(topScores[i]) + " pts") : "---";
        std::string fullLine = rankStr + scoreStr;

        sf::Text lineText(font, fullLine, 18);
        if (i == 0) {
            lineText.setFillColor(sf::Color(255, 215, 0)); // Vàng (Top 1)
        } else if (i == 1) {
            lineText.setFillColor(sf::Color(220, 220, 220)); // Bạc (Top 2)
        } else if (i == 2) {
            lineText.setFillColor(sf::Color(205, 127, 50)); // Đồng (Top 3)
        } else {
            lineText.setFillColor(sf::Color(230, 230, 230));
        }
        lineText.setOutlineThickness(1.2f);
        lineText.setOutlineColor(sf::Color::Black);

        auto bounds = lineText.getLocalBounds();
        lineText.setOrigin({bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f});
        lineText.setPosition({static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, startY + i * 38.0f});

        m_scoreEntries.push_back(lineText);
    }
}

// xử lý chọn thẻ độ khó và quay lại menu chính
void LeaderboardState::handleInput(const sf::Event& event) {
    if (const auto* mouseMoved = event.getIf<sf::Event::MouseMoved>()) {
        m_mousePos = {static_cast<float>(mouseMoved->position.x), static_cast<float>(mouseMoved->position.y)};
    }

    if (m_backButton.handleEvent(event, m_mousePos)) {
        return;
    }

    for (auto& tabBtn : m_tabButtons) {
        if (tabBtn.handleEvent(event, m_mousePos)) {
            return;
        }
    }

    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>()) {
        if (keyPressed->code == sf::Keyboard::Key::Escape || keyPressed->code == sf::Keyboard::Key::Backspace || keyPressed->code == sf::Keyboard::Key::M) {
            core::AssetManager::getInstance().playSound("click");
            m_stateMachine.changeState(std::make_unique<MenuState>(m_stateMachine, m_highScore));
        } else if (keyPressed->code == sf::Keyboard::Key::Tab || keyPressed->code == sf::Keyboard::Key::Right) {
            core::AssetManager::getInstance().playSound("click");
            selectTab((m_currentTabIndex + 1) % m_difficultyIds.size());
        } else if (keyPressed->code == sf::Keyboard::Key::Left) {
            core::AssetManager::getInstance().playSound("click");
            selectTab((m_currentTabIndex + m_difficultyIds.size() - 1) % m_difficultyIds.size());
        }
    }
}

// cập nhật trạng thái di chuột cho các nút bấm
void LeaderboardState::update(float /*dt*/) {
    m_backButton.update(m_mousePos);
    for (auto& tabBtn : m_tabButtons) {
        tabBtn.update(m_mousePos);
    }
}

// vẽ nền, bảng điểm và các nút trên màn hình bảng xếp hạng
void LeaderboardState::render(sf::RenderTarget& target) {
    target.clear(sf::Color(25, 20, 35));

    // Nền Parallax thành phố hoàng hôn
    if (m_bgSprite.has_value()) {
        target.draw(*m_bgSprite);
    }

    // Bảng Panel UI
    if (m_panelSprite.has_value()) {
        target.draw(*m_panelSprite);
    }

    // Header & Tabs
    if (m_titleText.has_value()) {
        target.draw(*m_titleText);
    }
    for (const auto& tabBtn : m_tabButtons) {
        tabBtn.render(target);
    }

    // Scores
    for (const auto& entry : m_scoreEntries) {
        target.draw(entry);
    }

    // Nút BACK
    m_backButton.render(target);
}

} // namespace states
