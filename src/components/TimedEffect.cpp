#include "components/TimedEffect.h"

namespace components {

// bắt đầu đếm ngược thời gian hiệu lực
void TimedEffect::start(float duration) {
    remaining = duration > 0.0f ? duration : 0.0f;
}

// giảm thời gian hiệu lực còn lại sau mỗi khung hình
void TimedEffect::tick(float dt) {
    if (remaining > 0.0f) {
        remaining -= dt;
        if (remaining < 0.0f) {
            remaining = 0.0f;
        }
    }
}

// đặt lại thời gian hiệu lực về không
void TimedEffect::reset() {
    remaining = 0.0f;
}

// kiểm tra xem hiệu ứng có đang hoạt động hay không
bool TimedEffect::active() const {
    return remaining > 0.0f;
}

} // namespace components
