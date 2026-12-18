#include "states/GameOverState.h"
#include "states/PlayState.h"
#include "states/MenuState.h"
#include "states/LeaderboardState.h"
#include "states/StateMachine.h"
#include "core/GameConfig.h"
#include "core/GameSettings.h"
#include "core/AssetManager.h"
#include "core/DifficultyConfig.h"
#include "ui/UiHelpers.h"
#include <cmath>

namespace states {

GameOverState::GameOverState(StateMachine& stateMachine, int score, int highScore)
    : m_stateMachine(stateMachine),
      m_score(score),
      m_highScore(highScore),
      m_isNewHighScore(score >= highScore && score > 0) {
    
    // Xác định loại huy chương theo mốc điểm
    if (m_score >= 40) {
        m_medalType = MedalType::Platinum;
    } else if (m_score >= 30) {
        m_medalType = MedalType::Gold;
    } else if (m_score >= 20) {
        m_medalType = MedalType::Silver;
    } else if (m_score >= 10) {
        m_medalType = MedalType::Bronze;
    } else {
        m_medalType = MedalType::None;
    }
}

// tạo hình ảnh vòng tròn và chữ cái cho huy chương đạt được
void GameOverState::initMedalVisuals(const sf::Font& font) {
    // Nhãn "MEDAL"
    m_medalLabel.emplace(font, "MEDAL", 16);
    m_medalLabel->setFillColor(sf::Color(255, 204, 0));
    m_medalLabel->setOutlineThickness(1.2f);
    m_medalLabel->setOutlineColor(sf::Color::Black);
    m_medalLabel->setPosition({115.0f, 175.0f});

    float medalCenterX = 145.0f;
    float medalCenterY = 240.0f;
    float outerRadius = 26.0f;
    float innerRadius = 21.0f;

    m_medalOuterCircle.setRadius(outerRadius);
    m_medalOuterCircle.setOrigin({outerRadius, outerRadius});
    m_medalOuterCircle.setPosition({medalCenterX, medalCenterY});
    m_medalOuterCircle.setOutlineThickness(2.0f);

    m_medalInnerCircle.setRadius(innerRadius);
    m_medalInnerCircle.setOrigin({innerRadius, innerRadius});
    m_medalInnerCircle.setPosition({medalCenterX, medalCenterY});

    std::string medalName = "NONE";
    std::string symbol = "-";
    sf::Color outerColor = sf::Color(80, 80, 80);
    sf::Color innerColor = sf::Color(50, 50, 50);
    sf::Color textColor = sf::Color(160, 160, 160);

    if (m_medalType == MedalType::Bronze) {
        medalName = "BRONZE";
        symbol = "B";
        outerColor = sf::Color(220, 140, 60);
        innerColor = sf::Color(175, 95, 30);
        textColor = sf::Color(230, 160, 80);
    } else if (m_medalType == MedalType::Silver) {
        medalName = "SILVER";
        symbol = "S";
        outerColor = sf::Color(235, 235, 235);
        innerColor = sf::Color(180, 180, 185);
        textColor = sf::Color(230, 230, 230);
    } else if (m_medalType == MedalType::Gold) {
        medalName = "GOLD";
        symbol = "G";
        outerColor = sf::Color(255, 225, 50);
        innerColor = sf::Color(215, 170, 0);
        textColor = sf::Color(255, 215, 0);
    } else if (m_medalType == MedalType::Platinum) {
        medalName = "PLATINUM";
        symbol = "P";
        outerColor = sf::Color(200, 245, 255);
        innerColor = sf::Color(110, 195, 230);
        textColor = sf::Color(160, 235, 255);
    }

    m_medalOuterCircle.setFillColor(outerColor);
    m_medalOuterCircle.setOutlineColor(sf::Color(30, 30, 30));
    m_medalInnerCircle.setFillColor(innerColor);

    // Ký hiệu chữ cái B / S / G / P ở giữa huy chương
    m_medalSymbol.emplace(font, symbol, 22);
    m_medalSymbol->setFillColor(sf::Color::White);
    m_medalSymbol->setOutlineThickness(1.5f);
    m_medalSymbol->setOutlineColor(sf::Color(30, 30, 30));
    auto symBounds = m_medalSymbol->getLocalBounds();
    m_medalSymbol->setOrigin({symBounds.position.x + symBounds.size.x / 2.0f, symBounds.position.y + symBounds.size.y / 2.0f});
    m_medalSymbol->setPosition({medalCenterX, medalCenterY});

    // Tên huy chương bên dưới vòng tròn
    m_medalNameText.emplace(font, medalName, 14);
    m_medalNameText->setFillColor(textColor);
    m_medalNameText->setOutlineThickness(1.2f);
    m_medalNameText->setOutlineColor(sf::Color::Black);
    auto nameBounds = m_medalNameText->getLocalBounds();
    m_medalNameText->setOrigin({nameBounds.position.x + nameBounds.size.x / 2.0f, nameBounds.position.y + nameBounds.size.y / 2.0f});
    m_medalNameText->setPosition({medalCenterX, medalCenterY + 36.0f});
}

// khởi tạo bảng điểm, huy chương và các nút khi kết thúc ván
void GameOverState::enter() {
    const sf::Font& font = core::AssetManager::getInstance().getFont("main");

    // GAME OVER title
    m_gameOverText.emplace(font, "GAME OVER", 42);
    m_gameOverText->setFillColor(sf::Color(255, 60, 60));
    m_gameOverText->setOutlineThickness(2.5f);
    m_gameOverText->setOutlineColor(sf::Color::Black);
    auto gob = m_gameOverText->getLocalBounds();
    m_gameOverText->setOrigin({gob.position.x + gob.size.x / 2.0f, gob.position.y + gob.size.y / 2.0f});
    m_gameOverText->setPosition({static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 90.0f});

    const auto& preset = core::DifficultyManager::getInstance().getCurrentPreset();

    // Difficulty text
    m_difficultyText.emplace(font, "Difficulty: " + preset.name, 16);
    m_difficultyText->setFillColor(sf::Color(100, 220, 255));
    m_difficultyText->setOutlineThickness(1.2f);
    m_difficultyText->setOutlineColor(sf::Color::Black);
    auto db = m_difficultyText->getLocalBounds();
    m_difficultyText->setOrigin({db.position.x + db.size.x / 2.0f, db.position.y + db.size.y / 2.0f});
    m_difficultyText->setPosition({static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 145.0f});

    // Khởi tạo Huy chương
    initMedalVisuals(font);

    // Score Label & Value (Bên phải bảng điểm)
    m_scoreLabel.emplace(font, "SCORE", 15);
    m_scoreLabel->setFillColor(sf::Color(255, 204, 0));
    m_scoreLabel->setOutlineThickness(1.2f);
    m_scoreLabel->setOutlineColor(sf::Color::Black);
    m_scoreLabel->setPosition({270.0f, 175.0f});

    m_scoreValue.emplace(font, std::to_string(m_score), 24);
    m_scoreValue->setFillColor(sf::Color::White);
    m_scoreValue->setOutlineThickness(1.5f);
    m_scoreValue->setOutlineColor(sf::Color::Black);
    m_scoreValue->setPosition({270.0f, 198.0f});

    // Best Label & Value
    m_bestLabel.emplace(font, "BEST", 15);
    m_bestLabel->setFillColor(sf::Color(255, 204, 0));
    m_bestLabel->setOutlineThickness(1.2f);
    m_bestLabel->setOutlineColor(sf::Color::Black);
    m_bestLabel->setPosition({270.0f, 235.0f});

    m_bestValue.emplace(font, std::to_string(m_highScore), 24);
    m_bestValue->setFillColor(sf::Color(255, 215, 0));
    m_bestValue->setOutlineThickness(1.5f);
    m_bestValue->setOutlineColor(sf::Color::Black);
    m_bestValue->setPosition({270.0f, 258.0f});

    // Nhãn "NEW!" nếu phá kỷ lục
    if (m_isNewHighScore) {
        m_newRecordBadge.emplace(font, "NEW!", 14);
        m_newRecordBadge->setFillColor(sf::Color(255, 50, 50));
        m_newRecordBadge->setOutlineThickness(1.2f);
        m_newRecordBadge->setOutlineColor(sf::Color::White);
        m_newRecordBadge->setPosition({345.0f, 264.0f});
    }

    // Nút PLAY AGAIN (Chơi lại)
    m_restartButton = ui::Button(font, "PLAY AGAIN", {static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 385.0f}, {210.0f, 48.0f}, 20);
    m_restartButton.setCallback([this]() {
        core::AssetManager::getInstance().playSound("click");
        m_stateMachine.changeState(std::make_unique<PlayState>(m_stateMachine));
    });

    // Nút MENU (Về menu chính)
    m_menuButton = ui::Button(font, "MENU", {static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 448.0f}, {210.0f, 48.0f}, 20);
    m_menuButton.setCallback([this]() {
        core::AssetManager::getInstance().playSound("click");
        m_stateMachine.changeState(std::make_unique<MenuState>(m_stateMachine, m_highScore));
    });

    // Nút LEADERBOARD (Xem bảng xếp hạng)
    m_leaderboardButton = ui::Button(font, "LEADERBOARD", {static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 510.0f}, {210.0f, 46.0f}, 18);
    m_leaderboardButton.setCallback([this]() {
        core::AssetManager::getInstance().playSound("click");
        m_stateMachine.changeState(std::make_unique<LeaderboardState>(m_stateMachine, m_highScore));
    });

    // Cache sprites
    m_bgSprite.emplace(ui::makeBackgroundSprite(core::GameSettings::getInstance().backgroundTheme, static_cast<float>(GameConfig::WINDOW_HEIGHT)));

    const sf::Texture& panelTex = core::AssetManager::getInstance().getTexture("ui.board_panel");
    m_panelSprite.emplace(panelTex);
    m_panelSprite->setScale({1.75f, 1.6f});
    m_panelSprite->setPosition({30.0f, 160.0f});
}

// dọn dẹp khi rời màn hình kết thúc
void GameOverState::exit() {
}

// xử lý bấm nút và phím tắt chơi lại, về menu hoặc xem bảng xếp hạng
void GameOverState::handleInput(const sf::Event& event) {
    if (const auto* mouseMoved = event.getIf<sf::Event::MouseMoved>()) {
        m_mousePos = {static_cast<float>(mouseMoved->position.x), static_cast<float>(mouseMoved->position.y)};
    }

    if (m_restartButton.handleEvent(event, m_mousePos)) return;
    if (m_menuButton.handleEvent(event, m_mousePos)) return;
    if (m_leaderboardButton.handleEvent(event, m_mousePos)) return;

    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>()) {
        if (keyPressed->code == sf::Keyboard::Key::R || keyPressed->code == sf::Keyboard::Key::Space) {
            core::AssetManager::getInstance().playSound("click");
            m_stateMachine.changeState(std::make_unique<PlayState>(m_stateMachine));
        } else if (keyPressed->code == sf::Keyboard::Key::M || keyPressed->code == sf::Keyboard::Key::Escape) {
            core::AssetManager::getInstance().playSound("click");
            m_stateMachine.changeState(std::make_unique<MenuState>(m_stateMachine, m_highScore));
        } else if (keyPressed->code == sf::Keyboard::Key::L) {
            core::AssetManager::getInstance().playSound("click");
            m_stateMachine.changeState(std::make_unique<LeaderboardState>(m_stateMachine, m_highScore));
        }
    }
}

// cập nhật hiệu ứng nhấp nháy kỷ lục mới và các nút bấm
void GameOverState::update(float dt) {
    m_newBadgeTimer += dt * 5.0f;
    if (m_newRecordBadge.has_value()) {
        // Nhấp nháy nhãn NEW!
        float alpha = (static_cast<int>(m_newBadgeTimer) % 2 == 0) ? 255.0f : 80.0f;
        sf::Color col = m_newRecordBadge->getFillColor();
        col.a = static_cast<std::uint8_t>(alpha);
        m_newRecordBadge->setFillColor(col);
    }

    m_restartButton.update(m_mousePos);
    m_menuButton.update(m_mousePos);
    m_leaderboardButton.update(m_mousePos);
}

// vẽ bảng kết quả, huy chương và các nút bấm
void GameOverState::render(sf::RenderTarget& target) {
    target.clear(sf::Color(25, 20, 35));

    // Nền Parallax tĩnh
    if (m_bgSprite.has_value()) {
        target.draw(*m_bgSprite);
    }

    // Board panel thành tích
    if (m_panelSprite.has_value()) {
        target.draw(*m_panelSprite);
    }

    if (m_gameOverText.has_value()) target.draw(*m_gameOverText);
    if (m_difficultyText.has_value()) target.draw(*m_difficultyText);

    // Vẽ phần Huy chương
    if (m_medalLabel.has_value()) target.draw(*m_medalLabel);
    target.draw(m_medalOuterCircle);
    target.draw(m_medalInnerCircle);
    if (m_medalSymbol.has_value()) target.draw(*m_medalSymbol);
    if (m_medalNameText.has_value()) target.draw(*m_medalNameText);

    // Vẽ phần Điểm số & Best
    if (m_scoreLabel.has_value()) target.draw(*m_scoreLabel);
    if (m_scoreValue.has_value()) target.draw(*m_scoreValue);
    if (m_bestLabel.has_value()) target.draw(*m_bestLabel);
    if (m_bestValue.has_value()) target.draw(*m_bestValue);
    if (m_newRecordBadge.has_value()) target.draw(*m_newRecordBadge);

    // Vẽ các nút bấm
    m_restartButton.render(target);
    m_menuButton.render(target);
    m_leaderboardButton.render(target);
}

} // namespace states
