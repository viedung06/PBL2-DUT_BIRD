#include "systems/PipeEffect.h"
#include "entities/Pipe.h"

namespace systems {

// vẽ hiệu ứng phụ của ống lên màn hình
void PipeEffect::render(sf::RenderTarget& target, const entities::Pipe& pipe) {
    (void)target;
    (void)pipe;
}

// thêm một hiệu ứng mới vào danh sách
void PipeEffectStack::addEffect(std::unique_ptr<PipeEffect> effect) {
    if (effect) {
        m_effects.push_back(std::move(effect));
    }
}

// cập nhật tất cả hiệu ứng đang gắn trên ống
void PipeEffectStack::update(float dt, entities::Pipe& pipe) {
    for (auto& effect : m_effects) {
        if (effect) {
            effect->update(dt, pipe);
        }
    }
}

// vẽ tất cả hiệu ứng đang gắn trên ống
void PipeEffectStack::render(sf::RenderTarget& target, const entities::Pipe& pipe) {
    for (auto& effect : m_effects) {
        if (effect) {
            effect->render(target, pipe);
        }
    }
}

// xóa toàn bộ hiệu ứng khỏi ống
void PipeEffectStack::clear() {
    m_effects.clear();
}

// kiểm tra danh sách hiệu ứng có đang trống không
bool PipeEffectStack::empty() const {
    return m_effects.empty();
}

} // namespace systems

