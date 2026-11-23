#include "systems/PipeEffect.h"
#include "entities/Pipe.h"

namespace systems {

void PipeEffect::render(sf::RenderTarget& target, const entities::Pipe& pipe) {
    (void)target;
    (void)pipe;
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

bool PipeEffectStack::empty() const {
    return m_effects.empty();
}

} // namespace systems

