#include "entities/Bird.h"
#include "core/AssetManager.h"
#include <algorithm>
#include <cmath>

namespace entities {

Bird::Bird()
    : Bird(sf::Vector2f(GameConfig::BIRD_START_X, GameConfig::BIRD_START_Y)) {
}

Bird::Bird(const sf::Vector2f& startPosition) {
    // Nạp texture parrot thật từ AssetManager
    const sf::Texture& texture = core::AssetManager::getInstance().getTexture("bird.parrot");
    setTexture(texture);

    // Collider cố định tách rời khỏi kích thước ảnh sprite (24x20 pixel)
    m_collider = components::ColliderComponent({24.0f, 20.0f}, {-12.0f, -10.0f});

    m_shieldBubble.setRadius(25.0f);
    m_shieldBubble.setOrigin({25.0f, 25.0f});
    m_shieldBubble.setFillColor(sf::Color(64, 164, 255, 90));
    m_shieldBubble.setOutlineThickness(2.5f);
    m_shieldBubble.setOutlineColor(sf::Color(130, 210, 255, 220));

    reset(startPosition);
}

void Bird::setTexture(const sf::Texture& texture) {
    m_render.setTexture(texture);
    auto size = texture.getSize();
    m_render.setOrigin({static_cast<float>(size.x) / 2.0f, static_cast<float>(size.y) / 2.0f});
    updateVisuals();
}

void Bird::handleEvent(const sf::Event& event) {
    if (m_isDead || m_isDying) return;

    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>()) {
        if (keyPressed->code == sf::Keyboard::Key::Space) {
            jump();
        }
    } else if (const auto* mousePressed = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mousePressed->button == sf::Mouse::Button::Left) {
            jump();
        }
    }
}

void Bird::jump() {
    if (m_isDead || m_isDying) return;

    m_velocityY = GameConfig::JUMP_VELOCITY;
    m_transform.rotation = sf::degrees(GameConfig::BIRD_ROTATION_UP);
    m_animator.triggerFlap(0.22f);
}

bool Bird::hasShield() const { return m_shield.active(); }
bool Bird::isInvulnerable() const { return m_invulnerable.active(); }

void Bird::triggerInvulnerability(float duration) {
    m_invulnerable.start(duration);
}

void Bird::activateShield(float duration) {
    m_shield.start(duration);
}

void Bird::activateEnlarge(float duration) {
    m_enlarge.start(duration);
}

void Bird::activateSpeedBoost(float duration) {
    m_speedBoost.start(duration);
}

void Bird::startDeathAnimation() {
    m_isDying = true;
    m_isDead = false;

    // Lực nảy nhẹ lên khi va chạm tạo cảm giác dội lại thật mắt
    m_velocityY = -130.0f;

    // Hủy bỏ toàn bộ buff
    m_shield.reset();
    m_invulnerable.reset();
    m_enlarge.reset();
    m_scaleEnlarge = 1.0f;
    m_speedBoost.reset();
}

void Bird::updateDeath(float dt) {
    if (!m_isDying) return;

    // Rơi tự do nhanh chóng với trọng lực
    m_velocityY += GameConfig::GRAVITY * 1.3f * dt;
    if (m_velocityY > GameConfig::BIRD_MAX_FALL_SPEED * 1.2f) {
        m_velocityY = GameConfig::BIRD_MAX_FALL_SPEED * 1.2f;
    }

    m_transform.position.y += m_velocityY * dt;

    // Chúc thẳng đầu xuống 90 độ
    float deg = m_transform.rotation.asDegrees();
    deg += 550.0f * dt;
    if (deg > 90.0f) {
        deg = 90.0f;
    }
    m_transform.rotation = sf::degrees(deg);

    // Kiểm tra chạm mặt đất
    float groundSurface = GameConfig::GROUND_Y - 14.0f;
    if (m_transform.position.y >= groundSurface) {
        m_transform.position.y = groundSurface;
        m_velocityY = 0.0f;
        m_isDying = false;
        m_isDead = true;
    }

    updateVisuals();
}

bool Bird::takeHit() {
    if (m_isDead || m_isDying || m_invulnerable.active()) {
        return false;
    }

    if (m_shield.active()) {
        m_shield.reset();
        triggerInvulnerability(1.5f);
        return false;
    }

    startDeathAnimation();
    return true;
}

float Bird::getModifiedSpeed(float baseSpeed) const {
    if (m_speedBoost.active()) {
        return baseSpeed * GameConfig::SCALE_SPEED;
    }
    return baseSpeed;
}

void Bird::update(float dt) {
    m_invulnerable.tick(dt);
    m_animator.update(dt);
    m_shield.tick(dt);
    m_enlarge.tick(dt);
    m_speedBoost.tick(dt);

    if (m_enlarge.active()) {
        float baseScale = GameConfig::SCALE_ENLARGE;
        if (m_enlarge.remaining <= 3.0f) {
            float pulse = std::sin(m_enlarge.remaining * 15.0f);
            m_scaleEnlarge = baseScale + pulse * 0.1f;
        } else {
            m_scaleEnlarge = baseScale;
        }
    } else {
        m_scaleEnlarge = 1.0f;
    }

    if (m_shield.active()) {
        m_shieldAnimTimer += dt * 4.0f;
        float pulse = 24.0f + std::sin(m_shieldAnimTimer) * 2.0f;
        m_shieldBubble.setRadius(pulse);
        m_shieldBubble.setOrigin({pulse, pulse});
    }

    updatePhysics(dt);
    updateRotation(dt);
    updateVisuals();
}

void Bird::updatePhysics(float dt) {
    m_velocityY += GameConfig::GRAVITY * dt;
    if (m_velocityY > GameConfig::BIRD_MAX_FALL_SPEED) {
        m_velocityY = GameConfig::BIRD_MAX_FALL_SPEED;
    }

    m_transform.position.y += m_velocityY * dt;

    if (m_transform.position.y < 0.0f) {
        m_transform.position.y = 0.0f;
        if (m_velocityY < 0.0f) {
            m_velocityY = 0.0f;
        }
    }
}

void Bird::updateRotation(float dt) {
    float deg = m_transform.rotation.asDegrees();
    if (m_velocityY > 0.0f) {
        deg += GameConfig::BIRD_ROTATION_SPEED * dt;
        if (deg > GameConfig::BIRD_ROTATION_DOWN_MAX) {
            deg = GameConfig::BIRD_ROTATION_DOWN_MAX;
        }
    } else {
        deg = GameConfig::BIRD_ROTATION_UP;
    }
    m_transform.rotation = sf::degrees(deg);
}

void Bird::updateVisuals() {
    m_transform.scale = {m_scaleEnlarge, m_scaleEnlarge * m_animator.getProceduralScaleY()};

    m_shieldBubble.setPosition(m_transform.position);
    m_shieldBubble.setScale({m_scaleEnlarge, m_scaleEnlarge});
}

void Bird::reset(const sf::Vector2f& startPosition) {
    m_transform.position = startPosition;
    m_velocityY = 0.0f;
    m_transform.rotation = sf::degrees(0.0f);
    m_isDying = false;
    m_isDead = false;
    m_shield.reset();
    m_invulnerable.reset();
    m_shieldAnimTimer = 0.0f;
    m_enlarge.reset();
    m_scaleEnlarge = 1.0f;
    m_speedBoost.reset();

    updateVisuals();
}

sf::Vector2f Bird::getPosition() const { return m_transform.position; }
void Bird::setPosition(const sf::Vector2f& pos) {
    m_transform.position = pos;
    updateVisuals();
}

sf::Angle Bird::getRotation() const { return m_transform.rotation; }

sf::FloatRect Bird::getHitbox() const {
    return m_collider.getAABB(m_transform.position, {m_scaleEnlarge, m_scaleEnlarge});
}

void Bird::render(sf::RenderTarget& target) {
    if (m_invulnerable.active()) {
        int blinkState = static_cast<int>(m_invulnerable.remaining * 20.0f) % 2;
        if (blinkState == 0) return;
    }

    if (m_render.hasSprite()) {
        m_render.draw(target, m_transform);
    }

    if (m_shield.active()) {
        sf::Color shieldColor = m_shieldBubble.getFillColor();
        if (m_shield.remaining <= 3.0f) {
            float sinVal = std::sin(m_shield.remaining * 15.0f);
            int alpha = static_cast<int>((sinVal + 1.0f) * 50.0f);
            shieldColor.a = static_cast<uint8_t>(std::clamp(alpha, 10, 150));
        } else {
            shieldColor.a = 100;
        }
        m_shieldBubble.setFillColor(shieldColor);
        target.draw(m_shieldBubble);
    }
}

} // namespace entities
