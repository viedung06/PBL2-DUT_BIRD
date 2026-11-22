#include "entities/Bird.hpp"
#include "core/AssetManager.hpp"
#include <algorithm>

namespace entities {

Bird::Bird() 
    : Bird(sf::Vector2f(GameConfig::BIRD_START_X, GameConfig::BIRD_START_Y)) {
}

Bird::Bird(const sf::Vector2f& startPosition) {
    initFallbackShapes();

    // Nạp texture parrot thật từ AssetManager
    const sf::Texture& texture = core::AssetManager::getInstance().getTexture("bird.parrot");
    setTexture(texture);

    // Collider cố định tách rời khỏi kích thước ảnh sprite (24x20 pixel)
    m_collider = components::ColliderComponent({24.0f, 20.0f}, {-12.0f, -10.0f});

    reset(startPosition);
}

void Bird::initFallbackShapes() {
    const float radius = 16.0f;
    m_bodyShape.setRadius(radius);
    m_bodyShape.setOrigin({radius, radius});
    m_bodyShape.setFillColor(sf::Color(255, 204, 0));
    m_bodyShape.setOutlineThickness(1.5f);
    m_bodyShape.setOutlineColor(sf::Color(40, 40, 40));

    m_wingShape.setRadius(8.0f);
    m_wingShape.setOrigin({8.0f, 8.0f});
    m_wingShape.setFillColor(sf::Color(245, 245, 245));
    m_wingShape.setOutlineThickness(1.0f);
    m_wingShape.setOutlineColor(sf::Color(50, 50, 50));

    m_eyeShape.setRadius(5.0f);
    m_eyeShape.setOrigin({5.0f, 5.0f});
    m_eyeShape.setFillColor(sf::Color::White);
    m_eyeShape.setOutlineThickness(1.0f);
    m_eyeShape.setOutlineColor(sf::Color::Black);

    m_pupilShape.setRadius(2.0f);
    m_pupilShape.setOrigin({2.0f, 2.0f});
    m_pupilShape.setFillColor(sf::Color::Black);

    m_beakShape.setPointCount(3);
    m_beakShape.setPoint(0, sf::Vector2f(0.0f, -5.0f));
    m_beakShape.setPoint(1, sf::Vector2f(12.0f, 0.0f));
    m_beakShape.setPoint(2, sf::Vector2f(0.0f, 5.0f));
    m_beakShape.setOrigin({0.0f, 0.0f});
    m_beakShape.setFillColor(sf::Color(255, 102, 0));
    m_beakShape.setOutlineThickness(1.0f);
    m_beakShape.setOutlineColor(sf::Color(50, 50, 50));

    m_shieldBubble.setRadius(25.0f);
    m_shieldBubble.setOrigin({25.0f, 25.0f});
    m_shieldBubble.setFillColor(sf::Color(64, 164, 255, 90));
    m_shieldBubble.setOutlineThickness(2.5f);
    m_shieldBubble.setOutlineColor(sf::Color(130, 210, 255, 220));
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
    m_rotation = sf::degrees(GameConfig::BIRD_ROTATION_UP);
    m_animator.triggerFlap(0.22f);
}

bool Bird::hasShield() const { return m_hasShield; }
void Bird::setHasShield(bool shield) { m_hasShield = shield; }

bool Bird::isInvulnerable() const { return m_isInvulnerable; }

void Bird::triggerInvulnerability(float duration) {
    m_isInvulnerable = true;
    m_invulnerableTimer = duration;
}

void Bird::startDeathAnimation() {
    m_isDying = true;
    m_isDead = false;

    // Lực nảy nhẹ lên khi va chạm tạo cảm giác dội lại thật mắt
    m_velocityY = -130.0f;

    // Hủy bỏ toàn bộ buff
    m_hasShield = false;
    m_isInvulnerable = false;
    m_hasEnlarge = false;
    m_ScaleEnlarge = 1.0f;
    m_hasSpeed = false;
}

void Bird::updateDeath(float dt) {
    if (!m_isDying) return;

    // Rơi tự do nhanh chóng với trọng lực
    m_velocityY += GameConfig::GRAVITY * 1.3f * dt;
    if (m_velocityY > GameConfig::BIRD_MAX_FALL_SPEED * 1.2f) {
        m_velocityY = GameConfig::BIRD_MAX_FALL_SPEED * 1.2f;
    }

    m_position.y += m_velocityY * dt;

    // Chúc thẳng đầu xuống 90 độ
    float deg = m_rotation.asDegrees();
    deg += 550.0f * dt;
    if (deg > 90.0f) {
        deg = 90.0f;
    }
    m_rotation = sf::degrees(deg);

    // Kiểm tra chạm mặt đất
    float groundSurface = GameConfig::GROUND_Y - 14.0f;
    if (m_position.y >= groundSurface) {
        m_position.y = groundSurface;
        m_velocityY = 0.0f;
        m_isDying = false;
        m_isDead = true;
    }

    updateVisuals();
}

bool Bird::takeHit() {
    if (m_isDead || m_isDying || m_isInvulnerable) {
        return false;
    }

    if (m_hasShield) {
        m_hasShield = false;
        triggerInvulnerability(1.5f);
        return false;
    }

    startDeathAnimation();
    return true;
}

void Bird::updateShield(float dt) {
    if (m_ShieldTimer >= 0.0f) {
        m_ShieldTimer -= dt;
        if (m_ShieldTimer <= 0.0f) {
            m_ShieldTimer = 0.0f;
            m_hasShield = false;
        }
    }
}

void Bird::setShieldTimer(float dt) { m_ShieldTimer = dt; }
float Bird::getShieldTimer() const { return m_ShieldTimer; }

bool Bird::hasEnlarge() const { return m_hasEnlarge; }
void Bird::setHasEnlarge(bool Enlarge) { m_hasEnlarge = Enlarge; }

void Bird::updateEnlarge(float dt) {
    if (m_EnlargeTimer > 0.0f) {
        m_EnlargeTimer -= dt;
        m_hasEnlarge = true;

        float baseScale = GameConfig::SCALE_ENLARGE;
        if (m_EnlargeTimer <= 3.0f) {
            float pulse = std::sin(m_EnlargeTimer * 15.0f);
            m_ScaleEnlarge = baseScale + pulse * 0.1f;
        } else {
            m_ScaleEnlarge = baseScale;
        }

        if (m_EnlargeTimer <= 0.0f) {
            m_EnlargeTimer = 0.0f;
            m_hasEnlarge = false;
            m_ScaleEnlarge = 1.0f;
        }
    } else {
        m_hasEnlarge = false;
        m_ScaleEnlarge = 1.0f;
    }
}

void Bird::setEnlargeTimer(float dt) { m_EnlargeTimer = dt; }
float Bird::getEnlargeTimer() const { return m_EnlargeTimer; }

bool Bird::hasSpeedBoost() const { return m_hasSpeed; }
void Bird::setHasSpeedBoost(bool boost) { m_hasSpeed = boost; }

void Bird::updateSpeedBoost(float dt) {
    if (m_SpeedBoostTimer > 0.0f) {
        m_SpeedBoostTimer -= dt;
    }

    if (m_SpeedBoostTimer <= 0.0f) {
        m_SpeedBoostTimer = 0.0f;
        m_hasSpeed = false;
    } else {
        m_hasSpeed = true;
    }
}

void Bird::setSpeedBoostTimer(float dt) { m_SpeedBoostTimer = dt; }
float Bird::getSpeedBoostTimer() const { return m_SpeedBoostTimer; }

float Bird::getModifiedSpeed(float baseSpeed) const {
    if (m_hasSpeed) {
        return baseSpeed * GameConfig::SCALE_SPEED;
    }
    return baseSpeed;
}

void Bird::update(float dt) {
    if (m_isInvulnerable) {
        m_invulnerableTimer -= dt;
        if (m_invulnerableTimer <= 0.0f) {
            m_isInvulnerable = false;
        }
    }

    m_animator.update(dt);
    updateShield(dt);
    updateEnlarge(dt);
    updateSpeedBoost(dt);

    if (m_hasShield) {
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

    m_position.y += m_velocityY * dt;

    if (m_position.y < 0.0f) {
        m_position.y = 0.0f;
        if (m_velocityY < 0.0f) {
            m_velocityY = 0.0f;
        }
    }
}

void Bird::updateRotation(float dt) {
    float deg = m_rotation.asDegrees();
    if (m_velocityY > 0.0f) {
        deg += GameConfig::BIRD_ROTATION_SPEED * dt;
        if (deg > GameConfig::BIRD_ROTATION_DOWN_MAX) {
            deg = GameConfig::BIRD_ROTATION_DOWN_MAX;
        }
    } else {
        deg = GameConfig::BIRD_ROTATION_UP;
    }
    m_rotation = sf::degrees(deg);
}

void Bird::updateVisuals() {
    m_transform.position = m_position;
    m_transform.rotation = m_rotation;
    m_transform.scale = {m_ScaleEnlarge, m_ScaleEnlarge * m_animator.getProceduralScaleY()};

    if (!m_render.hasSprite()) {
        m_bodyShape.setPosition(m_position);
        m_bodyShape.setRotation(m_rotation);
        m_bodyShape.setScale({m_ScaleEnlarge, m_ScaleEnlarge});

        const float rad = m_rotation.asRadians();
        const float cosA = std::cos(rad);
        const float sinA = std::sin(rad);

        sf::Vector2f wingOffset(-6.0f, 2.0f);
        m_wingShape.setPosition({m_position.x + wingOffset.x * cosA - wingOffset.y * sinA,
                                 m_position.y + wingOffset.x * sinA + wingOffset.y * cosA});
        m_wingShape.setRotation(m_rotation);
        m_wingShape.setScale({m_ScaleEnlarge, m_ScaleEnlarge});

        sf::Vector2f eyeOffset(6.0f, -5.0f);
        m_eyeShape.setPosition({m_position.x + eyeOffset.x * cosA - eyeOffset.y * sinA,
                                m_position.y + eyeOffset.x * sinA + eyeOffset.y * cosA});
        m_eyeShape.setScale({m_ScaleEnlarge, m_ScaleEnlarge});

        sf::Vector2f pupilOffset(8.0f, -5.0f);
        m_pupilShape.setPosition({m_position.x + pupilOffset.x * cosA - pupilOffset.y * sinA,
                                  m_position.y + pupilOffset.x * sinA + pupilOffset.y * cosA});
        m_pupilShape.setScale({m_ScaleEnlarge, m_ScaleEnlarge});

        sf::Vector2f beakOffset(10.0f, 2.0f);
        m_beakShape.setPosition({m_position.x + beakOffset.x * cosA - beakOffset.y * sinA,
                                 m_position.y + beakOffset.x * sinA + beakOffset.y * cosA});
        m_beakShape.setRotation(m_rotation);
        m_beakShape.setScale({m_ScaleEnlarge, m_ScaleEnlarge});
    }

    m_shieldBubble.setPosition(m_position);
    m_shieldBubble.setScale({m_ScaleEnlarge, m_ScaleEnlarge});
}

void Bird::reset(const sf::Vector2f& startPosition) {
    m_position = startPosition;
    m_velocityY = 0.0f;
    m_rotation = sf::degrees(0.0f);
    m_isDying = false;
    m_isDead = false;
    m_hasShield = false;
    m_isInvulnerable = false;
    m_invulnerableTimer = 0.0f;
    m_shieldAnimTimer = 0.0f;
    m_EnlargeTimer = 0.0f;
    m_hasEnlarge = false;
    m_ScaleEnlarge = 1.0f;
    m_SpeedBoostTimer = 0.0f;
    m_hasSpeed = false;

    updateVisuals();
}

sf::Vector2f Bird::getPosition() const { return m_position; }
void Bird::setPosition(const sf::Vector2f& pos) {
    m_position = pos;
    updateVisuals();
}

float Bird::getVelocityY() const { return m_velocityY; }
void Bird::setVelocityY(float vy) { m_velocityY = vy; }

sf::Angle Bird::getRotation() const { return m_rotation; }
float Bird::getRotationDegrees() const { return m_rotation.asDegrees(); }

void Bird::setRotation(sf::Angle angle) {
    m_rotation = angle;
    updateVisuals();
}

void Bird::setRotationDegrees(float degrees) {
    m_rotation = sf::degrees(degrees);
    updateVisuals();
}

sf::FloatRect Bird::getGlobalBounds() const {
    if (m_render.hasSprite()) {
        auto spriteOpt = m_render.getSprite();
        if (spriteOpt) {
            sf::Sprite spr = *spriteOpt;
            spr.setPosition(m_transform.position);
            spr.setRotation(m_transform.rotation);
            spr.setScale(m_transform.scale);
            return spr.getGlobalBounds();
        }
    }
    return sf::FloatRect({m_position.x - 16.0f, m_position.y - 16.0f}, {32.0f, 32.0f});
}

sf::FloatRect Bird::getHitbox() const {
    return m_collider.getAABB(m_transform.position, {m_ScaleEnlarge, m_ScaleEnlarge});
}

void Bird::setDead(bool dead) { m_isDead = dead; }

void Bird::render(sf::RenderTarget& target) {
    if (m_isInvulnerable) {
        int blinkState = static_cast<int>(m_invulnerableTimer * 20.0f) % 2;
        if (blinkState == 0) return;
    }

    if (m_render.hasSprite()) {
        m_render.draw(target, m_transform);
    } else {
        target.draw(m_bodyShape);
        target.draw(m_wingShape);
        target.draw(m_beakShape);
        target.draw(m_eyeShape);
        target.draw(m_pupilShape);
    }

    if (m_hasShield) {
        sf::Color shieldColor = m_shieldBubble.getFillColor();
        if (m_ShieldTimer <= 3.0f) {
            float sinVal = std::sin(m_ShieldTimer * 15.0f);
            int alpha = static_cast<int>((sinVal + 1.0f) * 50.0f);
            shieldColor.a = static_cast<uint8_t>(std::clamp(alpha, 10, 150));
        } else {
            shieldColor.a = 100;
        }
        m_shieldBubble.setFillColor(shieldColor);
        target.draw(m_shieldBubble);
    }
}

void Bird::draw(sf::RenderTarget& target, sf::RenderStates /*states*/) {
    render(target);
}

} // namespace entities
