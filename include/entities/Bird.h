#ifndef BIRD_HPP
#define BIRD_HPP

#include <SFML/Graphics.hpp>
#include <optional>
#include "core/GameConfig.h"
#include "components/TransformComponent.h"
#include "components/ColliderComponent.h"
#include "components/RenderComponent.h"
#include "components/AnimatorComponent.h"
#include "components/TimedEffect.h"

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

        void render(sf::RenderTarget& target);

        sf::Vector2f getPosition() const;
        void setPosition(const sf::Vector2f& pos);

        sf::Angle getRotation() const;

        sf::FloatRect getHitbox() const;

        bool hasShield() const;
        bool isInvulnerable() const;
        void triggerInvulnerability(float duration);
        bool takeHit();
        void activateShield(float duration);
        void activateEnlarge(float duration);
        void activateSpeedBoost(float duration);
        float getModifiedSpeed(float baseSpeed) const;

    private:
        void updatePhysics(float dt);
        void updateRotation(float dt);
        void updateVisuals();


        components::TransformComponent m_transform;
        components::ColliderComponent m_collider;
        components::RenderComponent m_render;
        components::AnimatorComponent m_animator;

        float m_velocityY{0.0f};
        bool m_isDying{false}; // Đang trong quá trình rơi té
        bool m_isDead{false};  // Đã chạm đất dừng lại hẳn

        components::TimedEffect m_shield;
        float m_shieldAnimTimer{0.0f};
        sf::CircleShape m_shieldBubble;
        components::TimedEffect m_invulnerable;

        components::TimedEffect m_enlarge;
        float m_scaleEnlarge{1.0f};

        components::TimedEffect m_speedBoost;
};

} 

#endif 
