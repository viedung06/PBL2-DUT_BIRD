#ifndef PIPE_HPP
#define PIPE_HPP

#include <SFML/Graphics.hpp>
#include <optional>
#include "core/GameConfig.hpp"
#include "systems/PipeEffect.hpp"

namespace entities {

/**
 * @brief Lớp đại diện cho một cặp ống chướng ngại vật (Ống trên & Ống dưới).
 * Thiết kế theo Composition (không kế thừa sf::Drawable).
 */
class Pipe {
public:
    Pipe() = default;
    Pipe(float startX, float gapY, 
         float gapSize = GameConfig::PIPE_GAP, 
         float width = GameConfig::PIPE_WIDTH);
    virtual ~Pipe() = default;

    bool hasSpawnedGift{false};

    void setTexture(const sf::Texture& topTexture, const sf::Texture& bottomTexture);
    virtual void update(float dt, float speed = GameConfig::PIPE_SPEED);
    bool isOffScreen() const;

    bool isPassed() const;
    void setPassed(bool passed);

    sf::FloatRect getTopHitbox() const;
    sf::FloatRect getBottomHitbox() const;
    sf::FloatRect getTopBounds() const;
    sf::FloatRect getBottomBounds() const;

    float getX() const;
    void setX(float x);

    float getGapY() const;
    void setGapY(float gapY);

    float getGapSize() const;
    void setGapSize(float gapSize);

    float getWidth() const;
    float getSpeed() const;
    void setSpeed(float speed);

    systems::PipeEffectStack& getEffectStack() { return m_effectStack; }
    const systems::PipeEffectStack& getEffectStack() const { return m_effectStack; }

    void render(sf::RenderTarget& target);
    void draw(sf::RenderTarget& target, sf::RenderStates states = sf::RenderStates::Default);

private:
    void initFallbackShapes();
    void updateVisuals();

private:
    float m_x{0.0f};
    float m_gapY{0.0f};
    float m_gapSize{GameConfig::PIPE_GAP};
    float m_width{GameConfig::PIPE_WIDTH};
    bool m_passed{false};

    std::optional<sf::Sprite> m_spriteTop;
    std::optional<sf::Sprite> m_spriteBottom;

    sf::RectangleShape m_topBodyShape;
    sf::RectangleShape m_topRimShape;
    sf::RectangleShape m_bottomBodyShape;
    sf::RectangleShape m_bottomRimShape;

    systems::PipeEffectStack m_effectStack;
};

} // namespace entities

#endif // PIPE_HPP
