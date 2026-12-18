#include "states/StateMachine.h"

namespace states {

StateMachine::~StateMachine() {
    clear();
}

// đặt yêu cầu đổi sang trạng thái mới
void StateMachine::changeState(std::unique_ptr<GameState> newState) {
    m_pendingAction = PendingAction::Change;
    m_pendingState = std::move(newState);
}

// đặt yêu cầu đẩy thêm trạng thái mới lên đỉnh ngăn xếp
void StateMachine::pushState(std::unique_ptr<GameState> newState) {
    m_pendingAction = PendingAction::Push;
    m_pendingState = std::move(newState);
}

// đặt yêu cầu gỡ bỏ trạng thái ở đỉnh ngăn xếp
void StateMachine::popState() {
    m_pendingAction = PendingAction::Pop;
}

// thực thi yêu cầu chuyển đổi trạng thái đang chờ
void StateMachine::applyPendingChanges() {
    if (m_pendingAction == PendingAction::None) {
        return;
    }

    switch (m_pendingAction) {
        case PendingAction::Change:
            if (!m_states.empty()) {
                m_states.back()->exit();
                m_states.pop_back();
            }
            if (m_pendingState) {
                m_states.push_back(std::move(m_pendingState));
                m_states.back()->enter();
            }
            break;

        case PendingAction::Push:
            if (m_pendingState) {
                m_states.push_back(std::move(m_pendingState));
                m_states.back()->enter();
            }
            break;

        case PendingAction::Pop:
            if (!m_states.empty()) {
                m_states.back()->exit();
                m_states.pop_back();
            }
            break;

        default:
            break;
    }

    m_pendingAction = PendingAction::None;
    m_pendingState = nullptr;
}

// chuyển sự kiện đầu vào cho trạng thái ở đỉnh ngăn xếp
void StateMachine::handleInput(const sf::Event& event) {
    if (!m_states.empty()) {
        m_states.back()->handleInput(event);
    }
}

// cập nhật logic cho trạng thái ở đỉnh ngăn xếp
void StateMachine::update(float dt) {
    if (!m_states.empty()) {
        m_states.back()->update(dt);
    }
}

// vẽ lần lượt các trạng thái từ đáy lên đỉnh ngăn xếp
void StateMachine::render(sf::RenderTarget& target) {
    // Nếu có nhiều state (ví dụ PlayState bên dưới PauseState), render từ đáy lên đỉnh
    for (const auto& state : m_states) {
        state->render(target);
    }
}

// kiểm tra ngăn xếp trạng thái có đang rỗng hay không
bool StateMachine::isEmpty() const noexcept {
    return m_states.empty();
}

// thoát và xóa toàn bộ các trạng thái đang có
void StateMachine::clear() {
    while (!m_states.empty()) {
        m_states.back()->exit();
        m_states.pop_back();
    }
    m_pendingAction = PendingAction::None;
    m_pendingState = nullptr;
}

} // namespace states

