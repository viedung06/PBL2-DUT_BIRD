#include "ui/UiHelpers.h"
#include "core/AssetManager.h"

namespace ui {

// tạo hình nền và phóng tỉ lệ vừa chiều cao mục tiêu
sf::Sprite makeBackgroundSprite(const std::string& textureKey, float targetHeight) {
    const sf::Texture& tex = core::AssetManager::getInstance().getTexture(textureKey);
    sf::Sprite sprite(tex);
    const float bgScale = targetHeight / static_cast<float>(tex.getSize().y);
    sprite.setScale({bgScale, bgScale});
    return sprite;
}

} // namespace ui
