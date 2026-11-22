#ifndef PIPE_EFFECT_HPP
#define PIPE_EFFECT_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

namespace entities {
class Pipe;
}

namespace systems {

class PipeEffect {
public:
    virtual ~PipeEffect() = default;
    virtual void update(float dt, entities::Pipe& pipe) = 0;
    virtual void render(sf::RenderTarget& target, const entities::Pipe& pipe) { (void)target; (void)pipe; }
};

class OscillatingPipeEffect : public PipeEffect {
public:
    explicit OscillatingPipeEffect(float amplitude = 20.0f, float frequency = 2.0f);
    void update(float dt, entities::Pipe& pipe) override;

private:
    float m_amplitude;
    float m_frequency;
    float m_time{0.0f};
    float m_baseGapY{0.0f};
    bool m_initialized{false};
};

class PipeEffectStack {
public:
    PipeEffectStack() = default;
    ~PipeEffectStack() = default;

    void addEffect(std::unique_ptr<PipeEffect> effect);
    void update(float dt, entities::Pipe& pipe);
    void render(sf::RenderTarget& target, const entities::Pipe& pipe);
    void clear();

    bool empty() const { return m_effects.empty(); }

private:
    std::vector<std::unique_ptr<PipeEffect>> m_effects;
};

} // namespace systems

#endif // PIPE_EFFECT_HPP

