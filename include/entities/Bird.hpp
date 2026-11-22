#ifndef BIRD_HPP
#define BIRD_HPP

#include <SFML/Graphics.hpp>
#include <optional>
#include <cmath>
#include "core/GameConfig.hpp"
#include "components/TransformComponent.hpp"
#include "components/ColliderComponent.hpp"
#include "components/RenderComponent.hpp"
#include "components/AnimatorComponent.hpp"

namespace entities {

/**
 * @brief Lớp đại diện cho chú chim DUT Bird.
 * Thiết kế theo Composition (không kế thừa sf::Drawable).
 * Bao gồm Transform, Collider, Render, Animator components.
 */
class Bird {
public:
    Bird();
    explicit Bird(const sf::Vector2f& startPosition);

    void setTexture(const sf::Texture& texture);
    void handleEvent(const sf::Event& event);
    void update(float dt);
    void jump();
    void reset(const sf::Vector2f& startPosition = {GameConfig::BIRD_START_X, GameConfig::BIRD_START_Y});

    // Hiệu ứng té / chết Flappy Bird
    void startDeathAnimation();
    void updateDeath(float dt);
    bool isDying() const { return m_isDying; }
    bool isDead() const { return m_isDead; }
    void setDead(bool dead);

    void render(sf::RenderTarget& target);
    void draw(sf::RenderTarget& target, sf::RenderStates states = sf::RenderStates::Default);

    sf::Vector2f getPosition() const;
    void setPosition(const sf::Vector2f& pos);

    float getVelocityY() const;
    void setVelocityY(float vy);

    sf::Angle getRotation() const;
    float getRotationDegrees() const;
    void setRotation(sf::Angle angle);
    void setRotationDegrees(float degrees);

    sf::FloatRect getGlobalBounds() const;
    sf::FloatRect getHitbox() const;

    bool hasShield() const;
    void setHasShield(bool shield);
    bool isInvulnerable() const;
    void triggerInvulnerability(float duration);
    bool takeHit();
    void updateShield(float dt);
    void setShieldTimer(float dt);
    float getShieldTimer() const;

    bool hasEnlarge() const;
    void setHasEnlarge(bool Enlarge);
    void updateEnlarge(float dt);
    void setEnlargeTimer(float dt);
    float getEnlargeTimer() const;

    bool hasSpeedBoost() const;
    void setHasSpeedBoost(bool boost);
    void updateSpeedBoost(float dt);
    float getSpeedBoostTimer() const;
    void setSpeedBoostTimer(float dt);
    float getModifiedSpeed(float dt) const;

private:
    void initFallbackShapes();
    void updatePhysics(float dt);
    void updateRotation(float dt);
    void updateVisuals();

private:
    components::TransformComponent m_transform;
    components::ColliderComponent m_collider;
    components::RenderComponent m_render;
    components::AnimatorComponent m_animator;

    sf::Vector2f m_position{GameConfig::BIRD_START_X, GameConfig::BIRD_START_Y};
    float m_velocityY{0.0f};
    sf::Angle m_rotation{sf::degrees(0.0f)};
    bool m_isDying{false}; // Đang trong quá trình rơi té
    bool m_isDead{false};  // Đã chạm đất dừng lại hẳn

    sf::CircleShape m_bodyShape;
    sf::CircleShape m_eyeShape;
    sf::CircleShape m_pupilShape;
    sf::ConvexShape m_beakShape;
    sf::CircleShape m_wingShape;

    bool m_hasShield{false};
    float m_ShieldTimer{0.0f};
    float m_shieldAnimTimer{0.0f};
    sf::CircleShape m_shieldBubble;
    bool m_isInvulnerable{false};
    float m_invulnerableTimer{0.0f};

    bool m_hasEnlarge{false};
    float m_EnlargeTimer{0.0f};
    float m_ScaleEnlarge{1.0f};

    bool m_hasSpeed{false};
    float m_SpeedBoostTimer{0.0f};
};

} // namespace entities

#endif // BIRD_HPP
