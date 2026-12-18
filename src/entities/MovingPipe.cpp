#include "entities/MovingPipe.h"
#include <cmath>
#include <algorithm>

namespace entities {

MovingPipe::MovingPipe(float startX, float gapY, float gapSize, float width, float amplitude, float frequency)
    : Pipe(startX, gapY, gapSize, width),
      m_baseGapY(gapY),
      m_amplitude(amplitude),
      m_frequency(frequency) {
}

// cập nhật vị trí ngang và dao động lên xuống của ống
void MovingPipe::update(float dt, float speed) {
    // 1. Cập nhật vị trí X trôi sang trái
    setX(getX() - speed * dt);

    // 2. Cập nhật dao động theo trục Y (hàm Sin)
    m_time += dt;
    float currentOffset = std::sin(m_time * m_frequency) * m_amplitude;
    float newGapY = m_baseGapY + currentOffset;

    // Giữ gapY nằm trong biên an toàn cách mép trên và mặt đất
    newGapY = std::clamp(newGapY, GameConfig::PIPE_MIN_GAP_Y + 15.0f, GameConfig::PIPE_MAX_GAP_Y - 15.0f);
    setGapY(newGapY);

    // 3. Cập nhật PipeEffectStack nếu có hiệu ứng bổ trợ
    getEffectStack().update(dt, *this);
}

// lấy biên độ dao động hiện tại
float MovingPipe::getAmplitude() const noexcept { return m_amplitude; }
// đặt biên độ dao động mới
void MovingPipe::setAmplitude(float amplitude) noexcept { m_amplitude = amplitude; }

// lấy tần số dao động hiện tại
float MovingPipe::getFrequency() const noexcept { return m_frequency; }
// đặt tần số dao động mới
void MovingPipe::setFrequency(float frequency) noexcept { m_frequency = frequency; }

} // namespace entities
