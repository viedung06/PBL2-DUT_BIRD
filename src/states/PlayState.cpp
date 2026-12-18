#include "states/PlayState.h"
#include "states/PauseState.h"
#include "states/GameOverState.h"
#include "states/StateMachine.h"
#include "systems/collisionmanage.h"
#include "core/GameConfig.h"
#include "core/GameSettings.h"
#include "core/AssetManager.h"
#include "core/DifficultyConfig.h"
#include "ui/UiHelpers.h"
#include <cmath>
#include <algorithm>

namespace states {

PlayState::PlayState(StateMachine& stateMachine)
    : m_stateMachine(stateMachine) {
}

// khởi tạo giao diện, thông số màn chơi và gắn sự kiện sinh hộp quà
void PlayState::enter() {
    const std::string& currentDiff = core::DifficultyManager::getInstance().getCurrentDifficultyId();
    m_scoreSystem.setDifficulty(currentDiff);

    const sf::Font& font = core::AssetManager::getInstance().getFont("main");
    const auto& preset = core::DifficultyManager::getInstance().getCurrentPreset();

    // Score Text ở giữa trên
    m_scoreText.emplace(font, "0", 38);
    m_scoreText->setFillColor(sf::Color::White);
    m_scoreText->setOutlineThickness(2.0f);
    m_scoreText->setOutlineColor(sf::Color::Black);
    auto sb = m_scoreText->getLocalBounds();
    m_scoreText->setOrigin({sb.position.x + sb.size.x / 2.0f, sb.position.y + sb.size.y / 2.0f});
    m_scoreText->setPosition({static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 35.0f});

    // Background sprite cache
    m_bgSprite.emplace(ui::makeBackgroundSprite(core::GameSettings::getInstance().backgroundTheme, GameConfig::GROUND_Y));

    // Flash shape cache
    m_flashShape.emplace(sf::Vector2f(static_cast<float>(GameConfig::WINDOW_WIDTH), static_cast<float>(GameConfig::WINDOW_HEIGHT)));
    m_flashShape->setFillColor(sf::Color::White);

    // Difficulty HUD Label (Góc trên bên trái)
    m_difficultyHudText.emplace(font, preset.name, 16);
    m_difficultyHudText->setFillColor(sf::Color(100, 220, 255));
    m_difficultyHudText->setOutlineThickness(1.2f);
    m_difficultyHudText->setOutlineColor(sf::Color::Black);
    m_difficultyHudText->setPosition({15.0f, 15.0f});

    // Nút Pause nhỏ góc trên bên phải
    m_pauseButton = ui::Button(font, "PAUSE", {static_cast<float>(GameConfig::WINDOW_WIDTH) - 45.0f, 25.0f}, {70.0f, 30.0f}, 14);
    m_pauseButton.setCallback([this]() {
        if (!m_bird.isDying() && !m_bird.isDead()) {
            core::AssetManager::getInstance().playSound("click");
            m_stateMachine.pushState(std::make_unique<PauseState>(m_stateMachine));
        }
    });
    // tinh chỉnh hộp quà vào giữa ống
    m_pipeSpawner.setOnPipeSpawned([this](const entities::Pipe& pipe) {
        const auto& preset = core::DifficultyManager::getInstance().getCurrentPreset();
        if (static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) < preset.rateGift) {
            float giftX = pipe.getX() + (pipe.getWidth() / 2.0f) - 16.0f;
            m_powerUpSystem.spawnGiftBox(giftX, pipe.getGapY() - 16.0f);
        }
    });

    resetGame();
}

// dọn dẹp khi rời màn hình chơi
void PlayState::exit() {
}

// đặt lại toàn bộ thực thể, bộ đếm và điểm số để bắt đầu ván mới
void PlayState::resetGame() {
    m_bird.reset();
    m_ground.reset();
    m_pipeSpawner.reset();
    m_powerUpSystem.reset();
    m_scoreSystem.resetCurrentScore();
    m_bgOffset = 0.0f;
    m_flashAlpha = 0.0f;
    m_deathDelayTimer = 0.0f;
    m_hasPlayedHitSound = false;
    m_hasPlayedDieSound = false;

    if (m_scoreText.has_value()) {
        m_scoreText->setString("0");
        auto sb = m_scoreText->getLocalBounds();
        m_scoreText->setOrigin({sb.position.x + sb.size.x / 2.0f, sb.position.y + sb.size.y / 2.0f});
        m_scoreText->setPosition({static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 35.0f});
    }
}

// xử lý điều khiển chim nhảy và tạm dừng trong trận đấu
void PlayState::handleInput(const sf::Event& event) {
    if (m_bird.isDying() || m_bird.isDead()) {
        return; // Đang té hoặc đã chết thì không nhận input điều khiển
    }

    if (const auto* mouseMoved = event.getIf<sf::Event::MouseMoved>()) {
        m_mousePos = {static_cast<float>(mouseMoved->position.x), static_cast<float>(mouseMoved->position.y)};
    }

    // Kiểm tra click vào nút Pause
    if (m_pauseButton.handleEvent(event, m_mousePos)) {
        return;
    }
    // kiểm tra bàn phím gõ gì sau đó trả về theo từng lệnh
    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>()) {
        if (keyPressed->code == sf::Keyboard::Key::P || keyPressed->code == sf::Keyboard::Key::Escape) {
            core::AssetManager::getInstance().playSound("click");
            m_stateMachine.pushState(std::make_unique<PauseState>(m_stateMachine)); //make_unique tạo đối tượng và quản lý bộ nhớ tự động
            return;
        }
        if (keyPressed->code == sf::Keyboard::Key::Space) {
            core::AssetManager::getInstance().playSound("flap");
        }
    } else if (const auto* mousePressed = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mousePressed->button == sf::Mouse::Button::Left) {
            core::AssetManager::getInstance().playSound("flap");
        }
    }

    m_bird.handleEvent(event);
}

// cập nhật vật lý, ống, hộp quà, va chạm và điểm số mỗi khung hình
void PlayState::update(float dt) {
    // 1. Cập nhật hiệu ứng chớp trắng flash khi va chạm
    if (m_flashAlpha > 0.0f) {
        m_flashAlpha = std::max(0.0f, m_flashAlpha - dt * 650.0f);
    }

    // 2. Nếu chim đang trong quá trình rơi té
    if (m_bird.isDying()) {
        m_bird.updateDeath(dt);

        // Khi chim vừa rơi chạm mặt đất
        if (m_bird.isDead() && !m_hasPlayedDieSound) {
            core::AssetManager::getInstance().playSound("die");
            m_hasPlayedDieSound = true;
        }
        return;
    }

    // 3. Nếu chim đã nằm yên trên mặt đất sau khi té
    if (m_bird.isDead()) {
        m_deathDelayTimer += dt;
        if (m_deathDelayTimer >= 0.45f) {
            // Ghi nhận điểm vào Top 10 của độ khó này
            m_scoreSystem.submitCurrentScore();

            // Chuyển sang màn hình GameOver trao huy chương
            m_stateMachine.changeState(std::make_unique<GameOverState>(
                m_stateMachine,
                m_scoreSystem.getCurrentScore(),
                m_scoreSystem.getHighScore()
            ));
        }
        return;
    }

    // 4. Chim còn sống -> cập nhật gameplay bình thường
    m_pauseButton.update(m_mousePos);
    m_bird.update(dt);

    const auto& preset = core::DifficultyManager::getInstance().getCurrentPreset();
    float currentSpeed = m_bird.getModifiedSpeed(preset.pipeSpeed);

    // Parallax background cuộn chậm 20%
    m_bgOffset += dt * (currentSpeed * 0.2f);

    m_ground.update(dt, currentSpeed);       
    m_pipeSpawner.update(dt, currentSpeed);
    m_powerUpSystem.update(dt, m_bird);

    // Tích hợp kiểm tra va chạm Item/Hộp quà thông qua PowerUpSystem
    if (m_powerUpSystem.collect(m_bird, m_scoreSystem)) {
        if (m_scoreText.has_value()) {
            m_scoreText->setString(std::to_string(m_scoreSystem.getCurrentScore()));
            auto sb = m_scoreText->getLocalBounds();
            m_scoreText->setOrigin({sb.position.x + sb.size.x / 2.0f, sb.position.y + sb.size.y / 2.0f});
            m_scoreText->setPosition({static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 35.0f});
        }
    }

    // Kiểm tra tính điểm khi qua ống
    if (m_pipeSpawner.checkPassedPipe(m_bird.getPosition().x)) {
        m_scoreSystem.addScore(preset.scoreMultiplier);
        core::AssetManager::getInstance().playSound("point");
        if (m_scoreText.has_value()) {
            m_scoreText->setString(std::to_string(m_scoreSystem.getCurrentScore()));
            auto sb = m_scoreText->getLocalBounds();
            m_scoreText->setOrigin({sb.position.x + sb.size.x / 2.0f, sb.position.y + sb.size.y / 2.0f});
            m_scoreText->setPosition({static_cast<float>(GameConfig::WINDOW_WIDTH) / 2.0f, 35.0f});
        }
    }

    // Kiểm tra va chạm ống & đất
    bool isHitDead = systems::collision::checkCollisions(
        m_bird,
        m_pipeSpawner.getPipes(),
        m_ground
    );

    if (isHitDead || m_bird.isDying() || m_bird.isDead()) {
        m_ground.setPaused(true);
        m_pipeSpawner.setPaused(true);

        if (!m_hasPlayedHitSound) {
            core::AssetManager::getInstance().playSound("hit");
            m_hasPlayedHitSound = true;
        }

        // Chớp trắng toàn màn hình 0.15s
        m_flashAlpha = 220.0f;

        // Nếu va chạm trực tiếp với mặt đất và đã chết ngay
        if (m_bird.isDead() && !m_hasPlayedDieSound) {
            core::AssetManager::getInstance().playSound("die");
            m_hasPlayedDieSound = true;
        }
    }
}

// vẽ nền cuộn, ống, hộp quà, mặt đất, chim và bảng điểm
void PlayState::render(sf::RenderTarget& target) {
    target.clear(sf::Color(25, 20, 35));

    // 1. Vẽ nền Parallax
    if (m_bgSprite.has_value()) {
        const auto& tex = m_bgSprite->getTexture();
        float bgScale = GameConfig::GROUND_Y / static_cast<float>(tex.getSize().y);
        float scaledBgWidth = static_cast<float>(tex.getSize().x) * bgScale;
        float bgX = -std::fmod(m_bgOffset, scaledBgWidth);

        m_bgSprite->setPosition({bgX, 0.0f});
        target.draw(*m_bgSprite);

        if (bgX + scaledBgWidth < GameConfig::WINDOW_WIDTH) {
            m_bgSprite->setPosition({bgX + scaledBgWidth, 0.0f});
            target.draw(*m_bgSprite);
        }
    }

    // 2. Vẽ ống
    m_pipeSpawner.draw(target);

    // 3. Vẽ hộp quà
    m_powerUpSystem.draw(target);

    // 4. Vẽ đất kim loại
    m_ground.render(target);

    // 5. Vẽ chim
    m_bird.render(target);

    // 6. Vẽ ScoreHUD nếu chưa kết thúc
    if (!m_bird.isDying() && !m_bird.isDead()) {
        if (m_difficultyHudText.has_value()) {
            target.draw(*m_difficultyHudText);
        }
        m_pauseButton.render(target);
    }

    if (m_scoreText.has_value()) {
        target.draw(*m_scoreText);
    }

    // 7. Hiệu ứng White Flash khi va chạm
    if (m_flashAlpha > 0.0f && m_flashShape.has_value()) {
        m_flashShape->setFillColor(sf::Color(255, 255, 255, static_cast<std::uint8_t>(m_flashAlpha)));
        target.draw(*m_flashShape);
    }
}

} // namespace states
