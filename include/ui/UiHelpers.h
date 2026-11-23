#ifndef UI_HELPERS_H
#define UI_HELPERS_H

#include <SFML/Graphics.hpp>
#include <string>

namespace ui {

void centerOrigin(sf::Text& text);
sf::Sprite makeBackgroundSprite(const std::string& textureKey, float targetHeight);

} // namespace ui

#endif // UI_HELPERS_H
