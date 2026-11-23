#ifndef POWER_UP_SYSTEM_H
#define POWER_UP_SYSTEM_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <optional>
#include <string>
#include "entities/Bird.h"
#include "core/GameConfig.h"

namespace systems {

class ScoreSystem;

enum class PowerUpType {
    Shield,       // Khiên bảo vệ
    SpeedBoost,   // Tăng tốc độ
    Enlarge,      // Phóng to chim
    Coin          // Thưởng thêm điểm (+3 điểm)
};

class GiftBox {
public:
    sf::Vector2f position;
    PowerUpType type{PowerUpType::Shield};
    bool collected{false};

    GiftBox() = default;
    GiftBox(float x, float y, PowerUpType pType);

    void update(float dt, float speed);
    void draw(sf::RenderTarget& target, const std::string& skinKey);
    sf::FloatRect getHitbox() const;

private:
    std::optional<sf::Sprite> m_sprite;
    std::string m_cachedSkinKey;
};

class PowerUpSystem {
public:
    PowerUpSystem() = default;
    ~PowerUpSystem() = default;

    void update(float dt, const entities::Bird& bird);
    void draw(sf::RenderTarget& target);

    // Sinh hộp quà ngẫu nhiên tại vị trí (x, y)
    void spawnGiftBox(float x, float y);

    // Kiểm tra và thu thập các hộp quà va chạm với chim
    bool collect(entities::Bird& bird, ScoreSystem& scoreSystem);

    void reset();

private:
    static void applyEffect(PowerUpType type, entities::Bird& bird, ScoreSystem& scoreSystem);


    std::vector<std::unique_ptr<GiftBox>> m_giftBoxes;
};

} // namespace systems

#endif // POWER_UP_SYSTEM_H
