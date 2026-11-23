#ifndef TIMED_EFFECT_H
#define TIMED_EFFECT_H

namespace components {

struct TimedEffect {
    float remaining{0.0f};

    void start(float duration);
    void tick(float dt);
    void reset();
    bool active() const;
};

} 

#endif 
