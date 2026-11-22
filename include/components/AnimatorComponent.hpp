#ifndef ANIMATOR_COMPONENT_HPP
#define ANIMATOR_COMPONENT_HPP

#include <cmath>

namespace components {

/**
 * @brief Quản lý nhịp đập cánh procedural flap (co giãn tỉ lệ trục Y mềm mại theo sine curve)
 */
class AnimatorComponent {
public:
    AnimatorComponent() = default;

    void triggerFlap(float duration = 0.25f) {
        m_timer = duration;
        m_duration = duration;
    }

    void update(float dt) {
        if (m_timer > 0.0f) {
            m_timer -= dt;
            if (m_timer < 0.0f) m_timer = 0.0f;
        }
    }

    float getProceduralScaleY() const {
        if (m_timer <= 0.0f || m_duration <= 0.0f) {
            return 1.0f;
        }
        float progress = 1.0f - (m_timer / m_duration);
        return 1.0f + 0.28f * std::sin(progress * 3.14159265f * 2.0f);
    }

    bool isFlapping() const { return m_timer > 0.0f; }

private:
    float m_timer{0.0f};
    float m_duration{0.25f};
};

} 
#endif 

