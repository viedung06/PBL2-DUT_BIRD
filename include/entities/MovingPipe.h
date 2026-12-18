#ifndef MOVING_PIPE_HPP
#define MOVING_PIPE_HPP

#include "entities/Pipe.h"

namespace entities {

/**
  MovingPipe: Loại ống chướng ngại vật mới dao động theo trục Y (lên / xuống).
  Kế thừa từ Pipe.
 */
class MovingPipe : public Pipe {
    public:
        MovingPipe(float startX, float gapY, 
                float gapSize = GameConfig::PIPE_GAP, 
                float width = GameConfig::PIPE_WIDTH,
                float amplitude = 32.0f,
                float frequency = 2.0f);
        ~MovingPipe() override = default;

        void update(float dt, float speed = GameConfig::PIPE_SPEED) override;

        float getAmplitude() const noexcept;
        void setAmplitude(float amplitude) noexcept;

        float getFrequency() const noexcept;
        void setFrequency(float frequency) noexcept;

    private:
        float m_baseGapY;
        float m_amplitude;
        float m_frequency;
        float m_time{0.0f};
};

} // namespace entities

#endif // MOVING_PIPE_HPP
