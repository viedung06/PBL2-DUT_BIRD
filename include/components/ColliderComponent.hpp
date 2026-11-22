#ifndef COLLIDER_COMPONENT_HPP
#define COLLIDER_COMPONENT_HPP

#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>

namespace components {

struct ColliderComponent {
    sf::Vector2f offset{0.0f, 0.0f};
    sf::Vector2f size{0.0f, 0.0f};

    ColliderComponent() = default;
    ColliderComponent(const sf::Vector2f& sz, const sf::Vector2f& off = {0.0f, 0.0f})
        : offset(off), size(sz) {}

    sf::FloatRect getAABB(const sf::Vector2f& position, const sf::Vector2f& scale = {1.0f, 1.0f}) const {
        return sf::FloatRect(
            {position.x + offset.x * scale.x, position.y + offset.y * scale.y},
            {size.x * scale.x, size.y * scale.y}
        );
    }
};

} // namespace components

#endif // COLLIDER_COMPONENT_HPP

