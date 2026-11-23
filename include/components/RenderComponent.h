#ifndef RENDER_COMPONENT_H
#define RENDER_COMPONENT_H

#include <SFML/Graphics.hpp>
#include <optional>
#include "components/TransformComponent.h"

namespace components {

class RenderComponent {
    private:
        std::optional<sf::Sprite> m_sprite;
    public:
        RenderComponent() = default;

        void setTexture(const sf::Texture& texture);
        void setOrigin(const sf::Vector2f& origin);
        void setColor(const sf::Color& color);
        void draw(sf::RenderTarget& target, const TransformComponent& transform);

        bool hasSprite() const;
        const std::optional<sf::Sprite>& getSprite() const;
        std::optional<sf::Sprite>& getSprite();

};

}

#endif 
