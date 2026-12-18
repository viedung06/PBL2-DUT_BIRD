#include "components/ColliderComponent.h"

namespace components {

ColliderComponent::ColliderComponent(const sf::Vector2f& sz, const sf::Vector2f& off)
    : offset(off), size(sz) {
}

// tính khung chữ nhật va chạm theo vị trí và tỉ lệ phóng
sf::FloatRect ColliderComponent::getAABB(const sf::Vector2f& position, const sf::Vector2f& scale) const {
    return sf::FloatRect(
        {position.x + offset.x * scale.x, position.y + offset.y * scale.y},
        {size.x * scale.x, size.y * scale.y}
    );
}

} 
