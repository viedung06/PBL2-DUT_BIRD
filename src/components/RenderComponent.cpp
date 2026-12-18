#include "components/RenderComponent.h"

namespace components {

// gán hình ảnh mới cho đối tượng hiển thị
void RenderComponent::setTexture(const sf::Texture& texture) {
    m_sprite.emplace(texture);
}

// đặt điểm neo xoay và phóng cho hình ảnh
void RenderComponent::setOrigin(const sf::Vector2f& origin) {
    if (m_sprite) {
        m_sprite->setOrigin(origin);
    }
}

// đặt màu sắc phủ lên hình ảnh
void RenderComponent::setColor(const sf::Color& color) {
    if (m_sprite) {
        m_sprite->setColor(color);
    }
}

// cập nhật vị trí rồi vẽ hình ảnh lên màn hình
void RenderComponent::draw(sf::RenderTarget& target, const TransformComponent& transform) {
    if (m_sprite) {
        m_sprite->setPosition(transform.position);
        m_sprite->setRotation(transform.rotation);
        m_sprite->setScale(transform.scale);
        target.draw(*m_sprite);
    }
}

// kiểm tra xem đối tượng đã có hình ảnh hay chưa
bool RenderComponent::hasSprite() const {
    return m_sprite.has_value();
}

// lấy tham chiếu hằng tới hình ảnh hiện tại
const std::optional<sf::Sprite>& RenderComponent::getSprite() const {
    return m_sprite;
}

// lấy tham chiếu tới hình ảnh hiện tại
std::optional<sf::Sprite>& RenderComponent::getSprite() {
    return m_sprite;
}

} // namespace components
