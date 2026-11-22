#ifndef GROUND_HPP
#define GROUND_HPP

#include <SFML/Graphics.hpp>
#include <optional>
#include "core/GameConfig.hpp"

namespace entities {

/**
 * @brief Lớp đại diện cho mặt đất trong trò chơi.
 * Thiết kế theo Composition (không kế thừa sf::Drawable).
 */
class Ground {
public:
    Ground();

    void setTexture(const sf::Texture& texture);
    void update(float dt, float speed = GameConfig::GROUND_SPEED);
    void reset();

    sf::FloatRect getHitbox() const;
    sf::FloatRect getBounds() const;
    float getOffsetY() const;

    void setPaused(bool paused);
    bool isPaused() const;

    void render(sf::RenderTarget& target);
    void draw(sf::RenderTarget& target, sf::RenderStates states = sf::RenderStates::Default);

private:
    void initFallbackShapes();

private:
    float m_offsetX{0.0f};
    float m_width{static_cast<float>(GameConfig::WINDOW_WIDTH)};
    float m_height{GameConfig::GROUND_HEIGHT};
    float m_posY{GameConfig::GROUND_Y};
    bool m_isPaused{false};

    std::optional<sf::Sprite> m_sprite;

    sf::RectangleShape m_grassShape;
    sf::RectangleShape m_dirtShape;
    sf::RectangleShape m_grassStripe;
};

} // namespace entities

#endif // GROUND_HPP
