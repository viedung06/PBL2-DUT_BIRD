#include "states/MenuState.h"
#include "states/PlayState.h"
#include "states/LeaderboardState.h"
#include "states/StateMachine.h"
#include "core/GameConfig.h"
#include "core/AssetManager.h"
#include "core/DifficultyConfig.h"
#include "core/GameSettings.h"
#include <cmath>

namespace states {

MenuState::MenuState(StateMachine& stateMachine)
    : m_stateMachine(stateMachine) {
}

// cập nhật chữ hiển thị trên nút bật tắt âm thanh
void MenuState::updateAudioButtonLabel() {
    bool isMuted = core::AssetManager::getInstance().isMuted();
    m_audioButton.setLabel(isMuted ? "SOUND: OFF" : "SOUND: ON");
}

// nạp và phóng tỉ lệ ảnh nền theo chủ đề đang chọn
void MenuState::updateBackgroundSprite() {
    const std::string& bgTheme = core::GameSettings::getInstance().backgroundTheme;
    const sf::Texture& bgTex = core::AssetManager::getInstance().getTexture(bgTheme);
    m_bgSprite.emplace(bgTex);
    auto texSize = bgTex.getSize();
    float bgScale = static_cast<float>(GameConfig::WINDOW_HEIGHT) / static_cast<float>(texSize.y);
    m_bgSprite->setScale({bgScale, bgScale});
}

// khởi tạo giao diện, nút bấm và hình ảnh cho màn hình chính
void MenuState::enter() {
    const sf::Font& font = core::AssetManager::getInstance().getFont("main");

    // Title
    m_titleText.emplace(font, "DUT BIRD", 42);
    m_titleText->setFillColor(sf::Color(255, 204, 0));
    m_titleText->setOutlineThickness(2.5f);
    m_titleText->setOutlineColor(sf::Color(40, 40, 40));
    auto titleBounds = m_titleText->getLocalBounds();
    m_titleText->setOrigin({titleBounds.position.x + titleBounds.size.x / 2.0f, titleBounds.position.y + titleBounds.size.y / 2.0f});
    m_titleText->setPosition({static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 85.0f});

    // Signature
    m_creditText.emplace(font, "Made by Dung & Huy", 12);
    m_creditText->setFillColor(sf::Color(255, 255, 255));
    m_creditText->setOutlineThickness(1.2f);
    m_creditText->setOutlineColor(sf::Color(40, 40, 40));
    auto creditBounds = m_creditText->getLocalBounds();
    m_creditText->setOrigin({creditBounds.position.x + creditBounds.size.x / 2.0f, creditBounds.position.y + creditBounds.size.y / 2.0f});
    m_creditText->setPosition({static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 125.0f});

    // Nút Bật/Tắt âm thanh (Góc trên bên phải)
    m_audioButton = ui::Button(font, "SOUND: ON", {static_cast<float>(GameConfig::WINDOW_WIDTH) - 68.0f, 26.0f}, {115.0f, 32.0f}, 14);
    m_audioButton.setCallback([this]() {
        core::GameSettings::getInstance().toggleMuteAndSave();
        updateAudioButtonLabel();
        if (!core::AssetManager::getInstance().isMuted()) {
            core::AssetManager::getInstance().playSound("click");
        }
    });
    updateAudioButtonLabel();

    // Nút PLAY
    m_playButton = ui::Button(font, "PLAY", {static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 310.0f}, {210.0f, 48.0f}, 22);
    m_playButton.setCallback([this]() {
        core::AssetManager::getInstance().playSound("click");
        m_stateMachine.changeState(std::make_unique<PlayState>(m_stateMachine));
    });

    // Nút LEADERBOARD
    m_leaderboardButton = ui::Button(font, "LEADERBOARD", {static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 375.0f}, {210.0f, 48.0f}, 20);
    m_leaderboardButton.setCallback([this]() {
        core::AssetManager::getInstance().playSound("click");
        m_stateMachine.changeState(std::make_unique<LeaderboardState>(m_stateMachine));
    });

    // Cache sprites
    updateBackgroundSprite();

    const sf::Texture& birdTex = core::AssetManager::getInstance().getTexture("bird.parrot");
    m_birdSprite.emplace(birdTex);
    m_birdSprite->setScale({2.4f, 2.4f});
    auto bBounds = m_birdSprite->getLocalBounds();
    m_birdSprite->setOrigin({bBounds.size.x / 2.0f, bBounds.size.y / 2.0f});

    // Gợi ý
    m_tipText.emplace(font, "Click or press SPACE to play\n[D] Diff | [G] Gift | [B] BG | [M] Sound", 14);
    m_tipText->setFillColor(sf::Color(200, 200, 200));
    m_tipText->setOutlineThickness(1.0f);
    m_tipText->setOutlineColor(sf::Color::Black);
    auto tipBounds = m_tipText->getLocalBounds();
    m_tipText->setOrigin({tipBounds.position.x + tipBounds.size.x / 2.0f, tipBounds.position.y + tipBounds.size.y / 2.0f});
    m_tipText->setPosition({static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 595.0f});

    refreshTexts();
}

// cập nhật nội dung chữ hiển thị độ khó, gói quà và hình nền
void MenuState::refreshTexts() {
    const sf::Font& font = core::AssetManager::getInstance().getFont("main");

    // Difficulty Option
    const auto& preset = core::DifficultyManager::getInstance().getCurrentPreset();
    m_difficultyText.emplace(font, "Difficulty: < " + preset.name + " >", 17);
    m_difficultyText->setFillColor(sf::Color(100, 220, 255));
    m_difficultyText->setOutlineThickness(1.2f);
    m_difficultyText->setOutlineColor(sf::Color::Black);
    auto diffBounds = m_difficultyText->getLocalBounds();
    m_difficultyText->setOrigin({diffBounds.position.x + diffBounds.size.x / 2.0f, diffBounds.position.y + diffBounds.size.y / 2.0f});
    m_difficultyText->setPosition({static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 440.0f});

    // Gift Skin Option
    std::string skinName = "CLASSIC";
    const std::string& skinKey = core::GameSettings::getInstance().giftSkin;
    if (skinKey == "gift.cyber") skinName = "CYBER";
    else if (skinKey == "gift.mystery") skinName = "MYSTERY";

    m_giftSkinText.emplace(font, "Gift Skin: < " + skinName + " >", 17);
    m_giftSkinText->setFillColor(sf::Color(255, 180, 80));
    m_giftSkinText->setOutlineThickness(1.2f);
    m_giftSkinText->setOutlineColor(sf::Color::Black);
    auto skinBounds = m_giftSkinText->getLocalBounds();
    m_giftSkinText->setOrigin({skinBounds.position.x + skinBounds.size.x / 2.0f, skinBounds.position.y + skinBounds.size.y / 2.0f});
    m_giftSkinText->setPosition({static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 475.0f});

    // Background Theme Option
    std::string bgName = "DEFAULT (CITY)";
    if (core::GameSettings::getInstance().backgroundTheme == "background.dut") {
        bgName = "DUT CAMPUS";
    }
    m_backgroundText.emplace(font, "Background: < " + bgName + " >", 17);
    m_backgroundText->setFillColor(sf::Color(140, 255, 140));
    m_backgroundText->setOutlineThickness(1.2f);
    m_backgroundText->setOutlineColor(sf::Color::Black);
    auto bgBounds = m_backgroundText->getLocalBounds();
    m_backgroundText->setOrigin({bgBounds.position.x + bgBounds.size.x / 2.0f, bgBounds.position.y + bgBounds.size.y / 2.0f});
    m_backgroundText->setPosition({static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 510.0f});
}

// xử lý chuột và phím tắt trên màn hình chính
void MenuState::handleInput(const sf::Event& event) {
    if (const auto* mouseMoved = event.getIf<sf::Event::MouseMoved>()) {
        m_mousePos = {static_cast<float>(mouseMoved->position.x), static_cast<float>(mouseMoved->position.y)};
    }

    if (m_audioButton.handleEvent(event, m_mousePos)) {
        return;
    }
    if (m_playButton.handleEvent(event, m_mousePos)) {
        return;
    }
    if (m_leaderboardButton.handleEvent(event, m_mousePos)) {
        return;
    }

    if (const auto* mouseReleased = event.getIf<sf::Event::MouseButtonReleased>()) {
        if (mouseReleased->button == sf::Mouse::Button::Left) {
            // Click vào text Difficulty
            if (m_difficultyText.has_value() && m_difficultyText->getGlobalBounds().contains(m_mousePos)) {
                core::DifficultyManager::getInstance().cycleDifficulty();
                core::AssetManager::getInstance().playSound("click");
                refreshTexts();
                return;
            }
            // Click vào text Gift Skin
            if (m_giftSkinText.has_value() && m_giftSkinText->getGlobalBounds().contains(m_mousePos)) {
                core::GameSettings::getInstance().cycleGiftSkin();
                core::AssetManager::getInstance().playSound("click");
                refreshTexts();
                return;
            }
            // Click vào text Background
            if (m_backgroundText.has_value() && m_backgroundText->getGlobalBounds().contains(m_mousePos)) {
                core::GameSettings::getInstance().cycleBackground();
                core::AssetManager::getInstance().playSound("click");
                updateBackgroundSprite();
                refreshTexts();
                return;
            }
        }
    }

    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>()) {
        if (keyPressed->code == sf::Keyboard::Key::Space || keyPressed->code == sf::Keyboard::Key::Enter) {
            core::AssetManager::getInstance().playSound("click");
            m_stateMachine.changeState(std::make_unique<PlayState>(m_stateMachine));
        } else if (keyPressed->code == sf::Keyboard::Key::L) {
            core::AssetManager::getInstance().playSound("click");
            m_stateMachine.changeState(std::make_unique<LeaderboardState>(m_stateMachine));
        } else if (keyPressed->code == sf::Keyboard::Key::D) {
            core::DifficultyManager::getInstance().cycleDifficulty();
            core::AssetManager::getInstance().playSound("click");
            refreshTexts();
        } else if (keyPressed->code == sf::Keyboard::Key::G) {
            core::GameSettings::getInstance().cycleGiftSkin();
            core::AssetManager::getInstance().playSound("click");
            refreshTexts();
        } else if (keyPressed->code == sf::Keyboard::Key::B) {
            core::GameSettings::getInstance().cycleBackground();
            core::AssetManager::getInstance().playSound("click");
            updateBackgroundSprite();
            refreshTexts();
        } else if (keyPressed->code == sf::Keyboard::Key::M) {
            // Phím M: Tắt / Bật âm thanh
            core::GameSettings::getInstance().toggleMuteAndSave();
            updateAudioButtonLabel();
            if (!core::AssetManager::getInstance().isMuted()) {
                core::AssetManager::getInstance().playSound("click");
            }
        } else if (keyPressed->code == sf::Keyboard::Key::Escape) {
            // Phím Escape ở menu chính: thoát trò chơi an toàn
            m_stateMachine.clear();
        }
    }
}

// cập nhật chuyển động chim và trạng thái nút bấm
void MenuState::update(float dt) {
    m_birdBobTimer += dt * 4.0f;
    m_playButton.update(m_mousePos);
    m_leaderboardButton.update(m_mousePos);
    m_audioButton.update(m_mousePos);
}

// vẽ nền, chim, tiêu đề và các nút bấm của màn hình chính
void MenuState::render(sf::RenderTarget& target) {
    target.clear(sf::Color(25, 20, 35));

    // Nền thành phố hoàng hôn
    if (m_bgSprite.has_value()) {
        target.draw(*m_bgSprite);
    }

    // Hình chim nhấp nhô nhẹ ở giữa
    if (m_birdSprite.has_value()) {
        float bobOffset = std::sin(m_birdBobTimer) * 7.0f;
        m_birdSprite->setPosition({static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 195.0f + bobOffset});
        target.draw(*m_birdSprite);
    }

    if (m_titleText.has_value()) target.draw(*m_titleText);
    if (m_creditText.has_value()) target.draw(*m_creditText);

    // Nút bấm
    m_audioButton.render(target);
    m_playButton.render(target);
    m_leaderboardButton.render(target);

    if (m_difficultyText.has_value()) target.draw(*m_difficultyText);
    if (m_giftSkinText.has_value()) target.draw(*m_giftSkinText);
    if (m_backgroundText.has_value()) target.draw(*m_backgroundText);
    if (m_tipText.has_value()) target.draw(*m_tipText);
}

} // namespace states
