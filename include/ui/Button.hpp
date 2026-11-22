#ifndef UI_BUTTON_HPP
#define UI_BUTTON_HPP

#include <SFML/Graphics.hpp>
#include <string>
#include <functional>
#include <optional>

namespace ui {

class Button {
public:
    Button() = default;
    Button(const sf::Font& font, const std::string& label, const sf::Vector2f& position, const sf::Vector2f& size, unsigned int characterSize = 20);

    void setLabel(const std::string& label);
    void setPosition(const sf::Vector2f& position);
    void setSize(const sf::Vector2f& size);

    void update(const sf::Vector2f& mousePos);
    bool handleEvent(const sf::Event& event, const sf::Vector2f& mousePos);
    void render(sf::RenderTarget& target) const;

    bool isHovered() const { return m_isHovered; }
    void setCallback(std::function<void()> callback) { m_onClick = callback; }

private:
    void updateVisuals();
    void centerText();

private:
    sf::RectangleShape m_shape;
    std::optional<sf::Text> m_text;
    bool m_isHovered{false};
    std::function<void()> m_onClick;

    // Màu viền trong suốt
    sf::Color m_idleBgColor{0, 0, 0, 100};
    sf::Color m_hoverBgColor{255, 255, 255, 40};
    sf::Color m_idleOutlineColor{200, 200, 200, 180};
    sf::Color m_hoverOutlineColor{255, 215, 0, 255}; // Sáng vàng khi hover
    sf::Color m_textColor{255, 255, 255, 240};
};

} // namespace ui

#endif // UI_BUTTON_HPP
