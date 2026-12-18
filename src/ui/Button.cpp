#include "ui/Button.h"

namespace ui {

    Button::Button(const sf::Font& font, const std::string& label, const sf::Vector2f& position, const sf::Vector2f& size, unsigned int characterSize) {
        m_shape.setSize(size);
        m_shape.setOrigin({size.x / 2.0f, size.y / 2.0f});
        m_shape.setPosition(position);
        m_shape.setOutlineThickness(1.5f);

        m_text.emplace(font, label, characterSize);
        m_text->setFillColor(m_textColor);
        m_text->setOutlineThickness(1.0f);
        m_text->setOutlineColor(sf::Color::Black);

        updateVisuals();
        centerText();
    }

    // đặt nội dung chữ hiển thị trên nút
    void Button::setLabel(const std::string& label) {
        if (m_text.has_value()) {
            m_text->setString(label);
            centerText();
        }
    }

    // đặt vị trí tâm của nút trên màn hình
    void Button::setPosition(const sf::Vector2f& position) {
        m_shape.setPosition(position);
        centerText();
    }

    // thay đổi kích thước khung nút
    void Button::setSize(const sf::Vector2f& size) {
        m_shape.setSize(size);
        m_shape.setOrigin({size.x / 2.0f, size.y / 2.0f});
        centerText();
    }

    // căn giữa nhãn chữ vào đúng tâm nút
    void Button::centerText() {
        if (!m_text.has_value()) return;
        auto bounds = m_text->getLocalBounds();
        m_text->setOrigin({bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f});
        m_text->setPosition(m_shape.getPosition());
    }

    // cập nhật màu nền và viền nút theo trạng thái trỏ chuột
    void Button::updateVisuals() {
        if (m_isHovered) {
            m_shape.setFillColor(m_hoverBgColor);
            m_shape.setOutlineColor(m_hoverOutlineColor);
            if (m_text.has_value()) {
                m_text->setFillColor(sf::Color(255, 230, 100));
            }
        } else {
            m_shape.setFillColor(m_idleBgColor);
            m_shape.setOutlineColor(m_idleOutlineColor);
            if (m_text.has_value()) {
                m_text->setFillColor(m_textColor);
            }
        }
    }

    // kiểm tra con trỏ chuột có đang nằm trên nút hay không
    void Button::update(const sf::Vector2f& mousePos) {
        bool hovered = m_shape.getGlobalBounds().contains(mousePos);
        if (hovered != m_isHovered) {
            m_isHovered = hovered;
            updateVisuals();
        }
    }

    // xử lý sự kiện nhả chuột trái để gọi hàm xử lý của nút
    bool Button::handleEvent(const sf::Event& event, const sf::Vector2f& mousePos) {
        if (const auto* mouseReleased = event.getIf<sf::Event::MouseButtonReleased>()) {
            if (mouseReleased->button == sf::Mouse::Button::Left) {
                if (m_shape.getGlobalBounds().contains(mousePos)) {
                    if (m_onClick) {
                        m_onClick();
                    }
                    return true;
                }
            }
        }
        return false;
    }

    // vẽ khung nút và chữ lên màn hình
    void Button::render(sf::RenderTarget& target) const {
        target.draw(m_shape);
        if (m_text.has_value()) {
            target.draw(*m_text);
        }
    }

    // trả về trạng thái chuột có đang trỏ vào nút hay không
    bool Button::isHovered() const {
        return m_isHovered;
    }

    // gán hàm xử lý sẽ chạy khi người dùng bấm nút
    void Button::setCallback(std::function<void()> callback) { //std::funtion<void()> kiểu dữ liệu dùng để lưu trữ một hàm 
        m_onClick = std::move(callback);
    }

} 
