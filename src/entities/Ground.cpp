#include "entities/Ground.h"
#include "core/AssetManager.h"
#include <cmath>

namespace entities {

Ground::Ground() {
    initFallbackShapes();

    // Nạp texture kim loại từ AssetManager
    const sf::Texture& groundTex = core::AssetManager::getInstance().getTexture("ground.metal");
    setTexture(groundTex);
}

// khởi tạo các hình khối màu dự phòng khi thiếu ảnh mặt đất
void Ground::initFallbackShapes() {
    const float grassHeight = 16.0f;
    const float dirtHeight = m_height - grassHeight;

    m_grassShape.setSize({m_width, grassHeight});
    m_grassShape.setPosition({0.0f, m_posY});
    m_grassShape.setFillColor(sf::Color(115, 191, 46));

    m_grassStripe.setSize({m_width, 4.0f});
    m_grassStripe.setPosition({0.0f, m_posY + grassHeight - 4.0f});
    m_grassStripe.setFillColor(sf::Color(90, 160, 35));

    m_dirtShape.setSize({m_width, dirtHeight});
    m_dirtShape.setPosition({0.0f, m_posY + grassHeight});
    m_dirtShape.setFillColor(sf::Color(222, 215, 150));
}

// gán hình ảnh cho mặt đất
void Ground::setTexture(const sf::Texture& texture) {
    m_sprite.emplace(texture);
}

// cuộn mặt đất sang trái theo tốc độ hiện tại
void Ground::update(float dt, float speed) {
    if (m_isPaused) return;

    m_offsetX += speed * dt;
    if (m_offsetX >= 48.0f) {
        m_offsetX = std::fmod(m_offsetX, 48.0f);
    }
}

// đặt lại vị trí cuộn và trạng thái tạm dừng của mặt đất
void Ground::reset() {
    m_offsetX = 0.0f;
    m_isPaused = false;
}

// lấy vùng va chạm của mặt đất
sf::FloatRect Ground::getHitbox() const {
    return sf::FloatRect(
        {0.0f, m_posY + GameConfig::HITBOX_GROUND_INSET_Y},
        {m_width, m_height - GameConfig::HITBOX_GROUND_INSET_Y}
    );
}

// lấy khung bao hình ảnh của mặt đất
sf::FloatRect Ground::getBounds() const {
    return sf::FloatRect({0.0f, m_posY}, {m_width, m_height});
}

// lấy tọa độ dọc mép trên mặt đất
float Ground::getOffsetY() const {
    return m_posY;
}

// tạm dừng hoặc tiếp tục cuộn mặt đất
void Ground::setPaused(bool paused) {
    m_isPaused = paused;
}

// vẽ lặp lại ảnh mặt đất phủ kín chiều ngang màn hình
void Ground::render(sf::RenderTarget& target) {
    if (m_sprite.has_value()) {
        const float tileWidth = 48.0f;
        float startX = -m_offsetX;

        for (float x = startX; x < m_width + tileWidth; x += tileWidth) {
            m_sprite->setPosition({x, m_posY});
            target.draw(*m_sprite);
        }
    } else {
        target.draw(m_grassShape);
        target.draw(m_grassStripe);
        target.draw(m_dirtShape);
    }
}

} // namespace entities
