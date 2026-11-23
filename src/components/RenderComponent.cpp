#include "components/RenderComponent.h"

namespace components {

void RenderComponent::setTexture(const sf::Texture& texture) {
    m_sprite.emplace(texture);
}

void RenderComponent::setOrigin(const sf::Vector2f& origin) {
    if (m_sprite) {
        m_sprite->setOrigin(origin);
    }
}

void RenderComponent::setColor(const sf::Color& color) {
    if (m_sprite) {
        m_sprite->setColor(color);
    }
}

void RenderComponent::draw(sf::RenderTarget& target, const TransformComponent& transform) {
    if (m_sprite) {
        m_sprite->setPosition(transform.position);
        m_sprite->setRotation(transform.rotation);
        m_sprite->setScale(transform.scale);
        target.draw(*m_sprite);
    }
}

bool RenderComponent::hasSprite() const {
    return m_sprite.has_value();
}

const std::optional<sf::Sprite>& RenderComponent::getSprite() const {
    return m_sprite;
}

std::optional<sf::Sprite>& RenderComponent::getSprite() {
    return m_sprite;
}

} // namespace components
