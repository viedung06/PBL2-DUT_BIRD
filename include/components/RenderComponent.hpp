#ifndef RENDER_COMPONENT_HPP
#define RENDER_COMPONENT_HPP

#include <SFML/Graphics.hpp>
#include <optional>
#include "components/TransformComponent.hpp"

namespace components {

class RenderComponent {
public:
    RenderComponent() = default;

    void setTexture(const sf::Texture& texture) {
        m_sprite.emplace(texture);
    }

    void setOrigin(const sf::Vector2f& origin) {
        m_origin = origin;
        if (m_sprite) {
            m_sprite->setOrigin(m_origin);
        }
    }

    void setColor(const sf::Color& color) {
        m_color = color;
        if (m_sprite) {
            m_sprite->setColor(m_color);
        }
    }

    void render(sf::RenderTarget& target, const TransformComponent& transform) const {
        if (m_sprite) {
            sf::Sprite spr = *m_sprite;
            spr.setPosition(transform.position);
            spr.setRotation(transform.rotation);
            spr.setScale(transform.scale);
            target.draw(spr);
        }
    }

    void draw(sf::RenderTarget& target, const TransformComponent& transform) {
        if (m_sprite) {
            m_sprite->setPosition(transform.position);
            m_sprite->setRotation(transform.rotation);
            m_sprite->setScale(transform.scale);
            target.draw(*m_sprite);
        }
    }

    bool hasSprite() const { return m_sprite.has_value(); }
    const std::optional<sf::Sprite>& getSprite() const { return m_sprite; }
    std::optional<sf::Sprite>& getSprite() { return m_sprite; }

private:
    std::optional<sf::Sprite> m_sprite;
    sf::Vector2f m_origin{0.0f, 0.0f};
    sf::Color m_color{sf::Color::White};
};

} 

#endif 

