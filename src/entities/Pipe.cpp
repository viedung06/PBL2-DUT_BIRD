#include "entities/Pipe.h"
#include "core/AssetManager.h"
#include <algorithm>

namespace entities {

Pipe::Pipe(float startX, float gapY, float gapSize, float width)
    : m_x(startX), m_gapY(gapY), m_gapSize(gapSize), m_width(width) {
    initFallbackShapes();

    // Nạp texture kim loại từ AssetManager
    const sf::Texture& pipeTex = core::AssetManager::getInstance().getTexture("pipe.metal");
    setTexture(pipeTex, pipeTex);

    updateVisuals();
}

void Pipe::initFallbackShapes() {
    sf::Color pipeColor(115, 191, 46);
    sf::Color outlineColor(60, 120, 20);
    const float outlineThickness = 2.0f;

    m_topBodyShape.setFillColor(pipeColor);
    m_topBodyShape.setOutlineThickness(outlineThickness);
    m_topBodyShape.setOutlineColor(outlineColor);

    m_topRimShape.setFillColor(pipeColor);
    m_topRimShape.setOutlineThickness(outlineThickness);
    m_topRimShape.setOutlineColor(outlineColor);

    m_bottomBodyShape.setFillColor(pipeColor);
    m_bottomBodyShape.setOutlineThickness(outlineThickness);
    m_bottomBodyShape.setOutlineColor(outlineColor);

    m_bottomRimShape.setFillColor(pipeColor);
    m_bottomRimShape.setOutlineThickness(outlineThickness);
    m_bottomRimShape.setOutlineColor(outlineColor);
}

void Pipe::setTexture(const sf::Texture& topTexture, const sf::Texture& bottomTexture) {
    m_spriteTop.emplace(topTexture);
    m_spriteBottom.emplace(bottomTexture);
    updateVisuals();
}

void Pipe::update(float dt, float speed) {
    m_x -= speed * dt;
    m_effectStack.update(dt, *this);
    updateVisuals();
}

void Pipe::updateVisuals() {
    const float halfGap = m_gapSize / 2.0f;
    const float topHeight = std::max(0.0f, m_gapY - halfGap);
    const float bottomY = m_gapY + halfGap;
    const float bottomHeight = std::max(0.0f, GameConfig::GROUND_Y - bottomY);

    if (m_spriteTop.has_value() && m_spriteBottom.has_value()) {
        auto topBounds = m_spriteTop->getLocalBounds();
        float texWidth = topBounds.size.x > 0.0f ? topBounds.size.x : 70.0f;
        float scaleX = m_width / texWidth;

        m_spriteTop->setScale({scaleX, -1.0f});
        m_spriteTop->setPosition({m_x, m_gapY - halfGap});

        m_spriteBottom->setScale({scaleX, 1.0f});
        m_spriteBottom->setPosition({m_x, m_gapY + halfGap});
    } else {
        const float rimHeight = 24.0f;
        const float rimExtraWidth = 8.0f;

        m_topBodyShape.setSize({m_width, std::max(0.0f, topHeight - rimHeight)});
        m_topBodyShape.setPosition({m_x, 0.0f});

        m_topRimShape.setSize({m_width + rimExtraWidth, rimHeight});
        m_topRimShape.setPosition({m_x - rimExtraWidth / 2.0f, std::max(0.0f, topHeight - rimHeight)});

        m_bottomRimShape.setSize({m_width + rimExtraWidth, rimHeight});
        m_bottomRimShape.setPosition({m_x - rimExtraWidth / 2.0f, bottomY});

        m_bottomBodyShape.setSize({m_width, std::max(0.0f, bottomHeight - rimHeight)});
        m_bottomBodyShape.setPosition({m_x, bottomY + rimHeight});
    }
}

bool Pipe::isOffScreen() const {
    return (m_x + m_width + 10.0f < 0.0f);
}

bool Pipe::isPassed() const {
    return m_passed;
}

void Pipe::setPassed(bool passed) {
    m_passed = passed;
}

sf::FloatRect Pipe::getTopBounds() const {
    const float topHeight = std::max(0.0f, m_gapY - (m_gapSize / 2.0f));
    return sf::FloatRect({m_x, 0.0f}, {m_width, topHeight});
}

sf::FloatRect Pipe::getBottomBounds() const {
    const float bottomY = m_gapY + (m_gapSize / 2.0f);
    const float bottomHeight = std::max(0.0f, GameConfig::GROUND_Y - bottomY);
    return sf::FloatRect({m_x, bottomY}, {m_width, bottomHeight});
}

sf::FloatRect Pipe::getTopHitbox() const {
    sf::FloatRect bounds = getTopBounds();
    return sf::FloatRect(
        {bounds.position.x + GameConfig::HITBOX_PIPE_INSET_X, 0.0f},
        {std::max(0.0f, bounds.size.x - 2.0f * GameConfig::HITBOX_PIPE_INSET_X),
         std::max(0.0f, bounds.size.y - GameConfig::HITBOX_PIPE_INSET_Y)}
    );
}

sf::FloatRect Pipe::getBottomHitbox() const {
    sf::FloatRect bounds = getBottomBounds();
    return sf::FloatRect(
        {bounds.position.x + GameConfig::HITBOX_PIPE_INSET_X,
         bounds.position.y + GameConfig::HITBOX_PIPE_INSET_Y},
        {std::max(0.0f, bounds.size.x - 2.0f * GameConfig::HITBOX_PIPE_INSET_X),
         std::max(0.0f, bounds.size.y - GameConfig::HITBOX_PIPE_INSET_Y)}
    );
}

float Pipe::getX() const { return m_x; }
void Pipe::setX(float x) {
    m_x = x;
    updateVisuals();
}

float Pipe::getGapY() const { return m_gapY; }
void Pipe::setGapY(float gapY) {
    m_gapY = gapY;
    updateVisuals();
}

float Pipe::getGapSize() const { return m_gapSize; }
void Pipe::setGapSize(float gapSize) {
    m_gapSize = gapSize;
    updateVisuals();
}

float Pipe::getWidth() const { return m_width; }

void Pipe::render(sf::RenderTarget& target) {
    if (m_spriteTop.has_value() && m_spriteBottom.has_value()) {
        target.draw(*m_spriteTop);
        target.draw(*m_spriteBottom);
    } else {
        target.draw(m_topBodyShape);
        target.draw(m_topRimShape);
        target.draw(m_bottomRimShape);
        target.draw(m_bottomBodyShape);
    }
    m_effectStack.render(target, *this);
}

systems::PipeEffectStack& Pipe::getEffectStack() {
    return m_effectStack;
}

const systems::PipeEffectStack& Pipe::getEffectStack() const {
    return m_effectStack;
}

} // namespace entities
