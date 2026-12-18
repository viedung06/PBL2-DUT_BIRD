#include "components/AnimatorComponent.h"
#include <cmath>

namespace components {

// bắt đầu bộ đếm thời gian cho nhịp đập cánh
void AnimatorComponent::triggerFlap(float duration) {
    m_timer = duration;
    m_duration = duration;
}

// cập nhật bộ đếm thời gian đập cánh theo từng khung hình
void AnimatorComponent::update(float dt) {
    if (m_timer > 0.0f) {
        m_timer -= dt;
        if (m_timer < 0.0f) {
            m_timer = 0.0f;
        }
    }
}

// tính hệ số co giãn theo trục dọc khi chim đập cánh
float AnimatorComponent::getProceduralScaleY() const {
    if (m_timer <= 0.0f || m_duration <= 0.0f) {
        return 1.0f;
    }
    float progress = 1.0f - (m_timer / m_duration);
    return 1.0f + 0.28f * std::sin(progress * 3.14159265f * 2.0f);
}

// kiểm tra xem chim có đang trong nhịp đập cánh hay không
bool AnimatorComponent::isFlapping() const {
    return m_timer > 0.0f;
}

} // namespace components
