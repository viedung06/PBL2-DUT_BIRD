#include "ui/UiHelpers.h"
#include "core/AssetManager.h"

namespace ui {

// đặt tâm căn giữa cho văn bản
void centerOrigin(sf::Text& text) {
    const auto bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x / 2.0f,
                    bounds.position.y + bounds.size.y / 2.0f});
}

// tạo hình nền và phóng tỉ lệ vừa chiều cao mục tiêu
sf::Sprite makeBackgroundSprite(const std::string& textureKey, float targetHeight) {
    const sf::Texture& tex = core::AssetManager::getInstance().getTexture(textureKey);
    sf::Sprite sprite(tex);
    const float bgScale = targetHeight / static_cast<float>(tex.getSize().y);
    sprite.setScale({bgScale, bgScale});
    return sprite;
}

} // namespace ui
