#ifndef TRANSFORM_COMPONENT_HPP
#define TRANSFORM_COMPONENT_HPP

#include <SFML/System/Vector2.hpp>
#include <SFML/System/Angle.hpp>

namespace components {

struct TransformComponent {
    sf::Vector2f position{0.0f, 0.0f};
    sf::Angle rotation{sf::degrees(0.0f)};
    sf::Vector2f scale{1.0f, 1.0f};

    TransformComponent() = default;
    TransformComponent(const sf::Vector2f& pos, sf::Angle rot = sf::degrees(0.0f), const sf::Vector2f& scl = {1.0f, 1.0f})
        : position(pos), rotation(rot), scale(scl) {}
};

} // namespace components

#endif // TRANSFORM_COMPONENT_HPP

