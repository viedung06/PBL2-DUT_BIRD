#include "systems/PowerUp.hpp"
#include "systems/ScoreSystem.hpp"
#include "core/AssetManager.hpp"
#include "core/GameSettings.hpp"
#include "core/DifficultyConfig.hpp"
#include <algorithm>
#include <random>

namespace systems {

namespace {
std::random_device g_rdPower;
std::mt19937 g_rngPower(g_rdPower());
std::uniform_real_distribution<float> g_dist01(0.0f, 1.0f);
}

// =================== GiftBox (Base Class) ===================

GiftBox::GiftBox(float x, float y, PowerUpType pType)
    : position(x, y),
      hitbox({x, y}, {32.0f, 32.0f}),
      type(pType),
      collected(false) {
}

void GiftBox::update(float dt, float speed) {
    position.x -= speed * dt;
    hitbox.position = position;
}

void GiftBox::draw(sf::RenderTarget& target) {
    const std::string& skinKey = core::GameSettings::getInstance().giftSkin;
    if (!m_sprite.has_value() || m_cachedSkinKey != skinKey) {
        m_cachedSkinKey = skinKey;
        const sf::Texture& tex = core::AssetManager::getInstance().getTexture(skinKey);
        m_sprite.emplace(tex);
    }

    m_sprite->setPosition(position);
    target.draw(*m_sprite);
}

void GiftBox::applyEffect(entities::Bird& bird, ScoreSystem& /*scoreSystem*/) {
    if (type == PowerUpType::Shield) {
        bird.setHasShield(true);
        bird.setShieldTimer(10.0f);
    } else if (type == PowerUpType::Enlarge) {
        bird.setHasEnlarge(true);
        bird.setEnlargeTimer(10.0f);
    } else if (type == PowerUpType::SpeedBoost) {
        bird.setHasSpeedBoost(true);
        bird.setSpeedBoostTimer(10.0f);
    }
}

// =================== CoinItem (Inherited from GiftBox) ===================

CoinItem::CoinItem(float x, float y)
    : GiftBox(x, y, PowerUpType::Coin) {
}

void CoinItem::applyEffect(entities::Bird& /*bird*/, ScoreSystem& scoreSystem) {
    // Ăn CoinItem thì được cộng thêm 3 điểm
    scoreSystem.addScore(GameConfig::COIN_BONUS_POINTS);
}

// =================== PowerUpSystem ===================

PowerUpSystem::PowerUpSystem() {
}

void PowerUpSystem::update(float dt, const entities::Bird& bird, datastructures::my_queue<std::unique_ptr<entities::Pipe>>& pipes) {
    // 1. Sinh hộp quà hoặc CoinItem khi có ống mới
    pipes.forEach([this](std::unique_ptr<entities::Pipe>& pipePtr) {
        if (pipePtr && !pipePtr->hasSpawnedGift) {
            pipePtr->hasSpawnedGift = true;

            const auto& preset = core::DifficultyManager::getInstance().getCurrentPreset();
            if (g_dist01(g_rngPower) < preset.rateGift) {
                float giftX = pipePtr->getX() + (pipePtr->getWidth() / 2.0f) - 16.0f; // 32x32 px center
                spawnGiftBox(giftX, pipePtr->getGapY() - 16.0f);
            }
        }
    });

    // 2. Cập nhật vị trí các hộp quà cùng tốc độ với ống theo chế độ
    const auto& preset = core::DifficultyManager::getInstance().getCurrentPreset();
    float currentSpeed = bird.getModifiedSpeed(preset.pipeSpeed);
    for (auto& boxPtr : m_giftBoxes) {
        if (boxPtr) {
            boxPtr->update(dt, currentSpeed);
        }
    }

    // 3. Xóa hộp quà ra khỏi màn hình hoặc đã ăn
    m_giftBoxes.erase(
        std::remove_if(m_giftBoxes.begin(), m_giftBoxes.end(), [](const std::unique_ptr<GiftBox>& boxPtr) {
            return !boxPtr || boxPtr->position.x + 36.0f < 0.0f || boxPtr->collected;
        }),
        m_giftBoxes.end()
    );
}

void PowerUpSystem::draw(sf::RenderTarget& target) {
    for (auto& boxPtr : m_giftBoxes) {
        if (boxPtr && !boxPtr->collected) {
            boxPtr->draw(target);
        }
    }
}

void PowerUpSystem::spawnGiftBox(float x, float y) {
    float randVal = g_dist01(g_rngPower);

    // Phân bố xác suất các hiệu ứng dựa trên GameConfig
    if (randVal < GameConfig::RATE_COIN) {
        // Sinh CoinItem (+3 điểm)
        m_giftBoxes.push_back(std::make_unique<CoinItem>(x, y));
    } else if (randVal < GameConfig::RATE_COIN + GameConfig::RATE_SHIELD) {
        // Sinh hộp quà Shield
        m_giftBoxes.push_back(std::make_unique<GiftBox>(x, y, PowerUpType::Shield));
    } else if (randVal < GameConfig::RATE_COIN + GameConfig::RATE_SHIELD + GameConfig::RATE_ENLARGE) {
        // Sinh hộp quà Enlarge
        m_giftBoxes.push_back(std::make_unique<GiftBox>(x, y, PowerUpType::Enlarge));
    } else {
        // Sinh hộp quà SpeedBoost
        m_giftBoxes.push_back(std::make_unique<GiftBox>(x, y, PowerUpType::SpeedBoost));
    }
}

void PowerUpSystem::reset() {
    m_giftBoxes.clear();
}

} // namespace systems
