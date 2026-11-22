#ifndef POWER_UP_SYSTEM_HPP
#define POWER_UP_SYSTEM_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "entities/Bird.hpp"
#include "entities/Pipe.hpp"
#include "core/GameConfig.hpp"
#include "datastructures/my_queue.hpp"

enum class PowerUpType {
    Shield,       // Khiên bảo vệ
    SpeedBoost,   // Tăng tốc độ
    Enlarge,      // Phóng to chim
    Coin          // CoinItem: thưởng thêm điểm (+3 điểm)
};

namespace systems {

class ScoreSystem;

// Lớp cơ sở đại diện cho một hộp quà / vật phẩm trên màn hình
class GiftBox {
public:
    sf::Vector2f position;
    sf::FloatRect hitbox;
    PowerUpType type{PowerUpType::Shield};
    bool collected{false};

    GiftBox() = default;
    GiftBox(float x, float y, PowerUpType pType);
    virtual ~GiftBox() = default;

    virtual void update(float dt, float speed);
    virtual void draw(sf::RenderTarget& target);
    virtual void applyEffect(entities::Bird& bird, ScoreSystem& scoreSystem);

private:
    std::optional<sf::Sprite> m_sprite;
    std::string m_cachedSkinKey;
};

// CoinItem kế thừa từ GiftBox: khi ăn sẽ cộng thêm điểm thưởng
class CoinItem : public GiftBox {
public:
    CoinItem(float x, float y);
    ~CoinItem() override = default;

    void applyEffect(entities::Bird& bird, ScoreSystem& scoreSystem) override;
};

class PowerUpSystem {
public:
    PowerUpSystem();
    ~PowerUpSystem() = default;

    void update(float dt, const entities::Bird& bird, datastructures::my_queue<std::unique_ptr<entities::Pipe>>& pipes);
    void draw(sf::RenderTarget& target);
    
    // Sinh hộp quà / CoinItem ngẫu nhiên
    void spawnGiftBox(float x, float y);

    // Truy cập danh sách hộp quà để CollisionManager xử lý va chạm
    std::vector<std::unique_ptr<GiftBox>>& getGiftBoxes() { return m_giftBoxes; }
    const std::vector<std::unique_ptr<GiftBox>>& getGiftBoxes() const { return m_giftBoxes; }

    void reset();

private:
    std::vector<std::unique_ptr<GiftBox>> m_giftBoxes;
};

} // namespace systems

#endif // POWER_UP_SYSTEM_HPP
