#ifndef ANIMATOR_COMPONENT_H
#define ANIMATOR_COMPONENT_H

namespace components {

class AnimatorComponent {
    private:
        float m_timer{0.0f};
        float m_duration{0.25f};

    public:
        AnimatorComponent() = default;

        void triggerFlap(float duration = 0.25f);
        void update(float dt);
        float getProceduralScaleY() const;
        bool isFlapping() const;

};

} 

#endif 
