#include "components/AnimatorComponent.h"
#include <cmath>

namespace components {

void AnimatorComponent::triggerFlap(float duration) {
    m_timer = duration;
    m_duration = duration;
}

void AnimatorComponent::update(float dt) {
    if (m_timer > 0.0f) {
        m_timer -= dt;
        if (m_timer < 0.0f) {
            m_timer = 0.0f;
        }
    }
}

float AnimatorComponent::getProceduralScaleY() const {
    if (m_timer <= 0.0f || m_duration <= 0.0f) {
        return 1.0f;
    }
    float progress = 1.0f - (m_timer / m_duration);
    return 1.0f + 0.28f * std::sin(progress * 3.14159265f * 2.0f);
}

bool AnimatorComponent::isFlapping() const {
    return m_timer > 0.0f;
}

} // namespace components
