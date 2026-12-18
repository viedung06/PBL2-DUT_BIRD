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
    virtual void render(sf::RenderTarget& target, const entities::Pipe& pipe);
};

class PipeEffectStack {
public:
    PipeEffectStack() = default;
    ~PipeEffectStack() = default;

    PipeEffectStack(PipeEffectStack&&) = default;
    PipeEffectStack& operator=(PipeEffectStack&&) = default;
    PipeEffectStack(const PipeEffectStack&) = delete;
    PipeEffectStack& operator=(const PipeEffectStack&) = delete;

    void addEffect(std::unique_ptr<PipeEffect> effect);
    void update(float dt, entities::Pipe& pipe);
    void render(sf::RenderTarget& target, const entities::Pipe& pipe);
    void clear();

    bool empty() const;

private:
    std::vector<std::unique_ptr<PipeEffect>> m_effects;
};

} // namespace systems

#endif // PIPE_EFFECT_HPP

