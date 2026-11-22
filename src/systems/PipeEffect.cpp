#include "systems/PipeEffect.hpp"
#include "entities/Pipe.hpp"
#include <cmath>

namespace systems {

OscillatingPipeEffect::OscillatingPipeEffect(float amplitude, float frequency)
    : m_amplitude(amplitude), m_frequency(frequency) {}

void OscillatingPipeEffect::update(float dt, entities::Pipe& pipe) {
    if (!m_initialized) {
        m_baseGapY = pipe.getGapY();
        m_initialized = true;
    }

    m_time += dt;
    float offset = std::sin(m_time * m_frequency * 3.14159265f * 2.0f) * m_amplitude;
    pipe.setGapY(m_baseGapY + offset);
}

void PipeEffectStack::addEffect(std::unique_ptr<PipeEffect> effect) {
    if (effect) {
        m_effects.push_back(std::move(effect));
    }
}

void PipeEffectStack::update(float dt, entities::Pipe& pipe) {
    for (auto& effect : m_effects) {
        if (effect) {
            effect->update(dt, pipe);
        }
    }
}

void PipeEffectStack::render(sf::RenderTarget& target, const entities::Pipe& pipe) {
    for (auto& effect : m_effects) {
        if (effect) {
            effect->render(target, pipe);
        }
    }
}

void PipeEffectStack::clear() {
    m_effects.clear();
}

} // namespace systems

