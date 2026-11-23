#include "systems/PowerUp.h"
#include "systems/ScoreSystem.h"
#include "core/AssetManager.h"
#include "core/GameSettings.h"
#include "core/DifficultyConfig.h"
#include <algorithm>
#include <random>

namespace systems {

namespace {
std::random_device g_rdPower;
std::mt19937 g_rngPower(g_rdPower());
std::uniform_real_distribution<float> g_dist01(0.0f, 1.0f);
}

// =================== GiftBox ===================

GiftBox::GiftBox(float x, float y, PowerUpType pType)
    : position(x, y),
      type(pType),
      collected(false) {
}

void GiftBox::update(float dt, float speed) {
    position.x -= speed * dt;
}

sf::FloatRect GiftBox::getHitbox() const {
    return sf::FloatRect(position, {32.0f, 32.0f});
}

void GiftBox::draw(sf::RenderTarget& target, const std::string& skinKey) {
    if (!m_sprite.has_value() || m_cachedSkinKey != skinKey) {
        m_cachedSkinKey = skinKey;
        const sf::Texture& tex = core::AssetManager::getInstance().getTexture(skinKey);
        m_sprite.emplace(tex);
    }

    m_sprite->setPosition(position);
    target.draw(*m_sprite);
}

// =================== PowerUpSystem ===================

void PowerUpSystem::applyEffect(PowerUpType type, entities::Bird& bird, ScoreSystem& scoreSystem) {
    switch (type) {
        case PowerUpType::Shield:
            bird.activateShield(GameConfig::POWERUP_DURATION);
            break;
        case PowerUpType::Enlarge:
            bird.activateEnlarge(GameConfig::POWERUP_DURATION);
            break;
        case PowerUpType::SpeedBoost:
            bird.activateSpeedBoost(GameConfig::POWERUP_DURATION);
            break;
        case PowerUpType::Coin:
            scoreSystem.addScore(GameConfig::COIN_BONUS_POINTS);
            break;
    }
}

void PowerUpSystem::update(float dt, const entities::Bird& bird) {
    const auto& preset = core::DifficultyManager::getInstance().getCurrentPreset();
    float currentSpeed = bird.getModifiedSpeed(preset.pipeSpeed);

    for (auto& boxPtr : m_giftBoxes) {
        if (boxPtr) {
            boxPtr->update(dt, currentSpeed);
        }
    }

    m_giftBoxes.erase(
        std::remove_if(m_giftBoxes.begin(), m_giftBoxes.end(), [](const std::unique_ptr<GiftBox>& boxPtr) {
            return !boxPtr || boxPtr->position.x + 36.0f < 0.0f || boxPtr->collected;
        }),
        m_giftBoxes.end()
    );
}

void PowerUpSystem::draw(sf::RenderTarget& target) {
    const std::string& skinKey = core::GameSettings::getInstance().giftSkin;
    for (auto& boxPtr : m_giftBoxes) {
        if (boxPtr && !boxPtr->collected) {
            boxPtr->draw(target, skinKey);
        }
    }
}

void PowerUpSystem::spawnGiftBox(float x, float y) {
    float randVal = g_dist01(g_rngPower);

    PowerUpType type = PowerUpType::SpeedBoost;
    if (randVal < GameConfig::RATE_COIN) {
        type = PowerUpType::Coin;
    } else if (randVal < GameConfig::RATE_COIN + GameConfig::RATE_SHIELD) {
        type = PowerUpType::Shield;
    } else if (randVal < GameConfig::RATE_COIN + GameConfig::RATE_SHIELD + GameConfig::RATE_ENLARGE) {
        type = PowerUpType::Enlarge;
    }

    m_giftBoxes.push_back(std::make_unique<GiftBox>(x, y, type));
}

bool PowerUpSystem::collect(entities::Bird& bird, ScoreSystem& scoreSystem) {
    if (bird.isDead()) {
        return false;
    }

    const sf::FloatRect birdBox = bird.getHitbox();
    bool itemCollected = false;

    for (auto& boxPtr : m_giftBoxes) {
        if (boxPtr && !boxPtr->collected && birdBox.findIntersection(boxPtr->getHitbox()).has_value()) {
            boxPtr->collected = true;
            applyEffect(boxPtr->type, bird, scoreSystem);
            itemCollected = true;
            core::AssetManager::getInstance().playSound("point");
        }
    }

    return itemCollected;
}

void PowerUpSystem::reset() {
    m_giftBoxes.clear();
}

} // namespace systems
