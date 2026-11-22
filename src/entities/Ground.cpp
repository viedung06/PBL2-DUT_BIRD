#include "entities/Ground.hpp"
#include "core/AssetManager.hpp"
#include <cmath>

namespace entities {

Ground::Ground() {
    initFallbackShapes();

    // Nạp texture kim loại từ AssetManager
    const sf::Texture& groundTex = core::AssetManager::getInstance().getTexture("ground.metal");
    setTexture(groundTex);
}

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

void Ground::setTexture(const sf::Texture& texture) {
    m_sprite.emplace(texture);
}

void Ground::update(float dt, float speed) {
    if (m_isPaused) return;

    m_offsetX += speed * dt;
    if (m_offsetX >= 48.0f) {
        m_offsetX = std::fmod(m_offsetX, 48.0f);
    }
}

void Ground::reset() {
    m_offsetX = 0.0f;
    m_isPaused = false;
}

sf::FloatRect Ground::getHitbox() const {
    return sf::FloatRect(
        {0.0f, m_posY + GameConfig::HITBOX_GROUND_INSET_Y},
        {m_width, m_height - GameConfig::HITBOX_GROUND_INSET_Y}
    );
}

sf::FloatRect Ground::getBounds() const {
    return sf::FloatRect({0.0f, m_posY}, {m_width, m_height});
}

float Ground::getOffsetY() const {
    return m_posY;
}

void Ground::setPaused(bool paused) {
    m_isPaused = paused;
}

bool Ground::isPaused() const {
    return m_isPaused;
}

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

void Ground::draw(sf::RenderTarget& target, sf::RenderStates /*states*/) {
    render(target);
}

} // namespace entities
