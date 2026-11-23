#include "components/TimedEffect.h"

namespace components {

void TimedEffect::start(float duration) {
    remaining = duration > 0.0f ? duration : 0.0f;
}

void TimedEffect::tick(float dt) {
    if (remaining > 0.0f) {
        remaining -= dt;
        if (remaining < 0.0f) {
            remaining = 0.0f;
        }
    }
}

void TimedEffect::reset() {
    remaining = 0.0f;
}

bool TimedEffect::active() const {
    return remaining > 0.0f;
}

} // namespace components
