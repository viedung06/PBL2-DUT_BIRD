#include"systems/PowerUp.hpp"
#include <algorithm>
#include<random>
namespace systems{
    namespace {
std::random_device g_rdPower;
std::mt19937 g_rngPower(g_rdPower());
std::uniform_real_distribution<float> g_dist01(0.0f, 1.0f);
}
   // 1. Cập nhật vị trí hộp quà di chuyển trôi sang trái (cùng tốc độ với ống nước)
void GiftBox::update(float dt, float speed) {
    position.x -= speed * dt;
    hitbox.position = position; // Cập nhật lại vị trí hitbox đi theo sprite/hình vẽ
}

// 2. Vẽ hộp quà lên màn hình
void GiftBox::draw(sf::RenderTarget& target) const {
    // Tạm thời dùng hình chữ nhật hoặc sprite để vẽ hộp quà
    sf::RectangleShape rect(sf::Vector2f(30.0f, 30.0f));
    rect.setPosition(position);
    rect.setFillColor(sf::Color::Yellow); // Màu vàng cho hộp quà/item
    target.draw(rect);
}

// --- Khởi tạo PowerUpSystem ---
PowerUpSystem::PowerUpSystem() {
    // Constructor mặc định
}
void PowerUpSystem::update(float dt, entities::Bird& bird, datastructures::my_queue<std::unique_ptr<entities::Pipe>>& pipes) {
    // --- 1. TỰ ĐỘNG SINH HỘP QUÀ KHI CÓ ỐNG MỚI ---
    pipes.forEach([this](std::unique_ptr<entities::Pipe>& pipePtr) {
        // Chỉ cần check pipePtr và cờ chưa xét -> Chạy đúng 1 lần duy nhất cho đời của ống!
        if (pipePtr && !pipePtr->hasSpawnedGift) {
            pipePtr->hasSpawnedGift = true; // Khóa lại vĩnh viễn cho ống này

            // Tỉ lệ ngẫu nhiên xuất hiện hộp quà (đúng tỷ lệ Rate_spawn_giftbox = 0.2)
            if (g_dist01(g_rngPower) < GameConfig::Rate_spawn_giftbox) {
                float giftX = pipePtr->getX() + (pipePtr->getWidth() / 2.0f) - 15.0f; // 15.0f là một nửa chiều rộng hộp quà (30.0f)
                spawnGiftBox(giftX, pipePtr->getGapY());
            }
        }
    });

    // --- 2. Cập nhật vị trí các hộp quà đang có theo tốc độ động của chim ---
    float currentSpeed = bird.getModifiedSpeed(GameConfig::PIPE_SPEED);
    for (auto& box : m_giftBoxes) {
        box.update(dt, currentSpeed); 
    }

    // --- 3. Xóa hộp quà khi bay ra khỏi màn hình hoặc đã bị nhặt ---
    m_giftBoxes.erase(
        std::remove_if(m_giftBoxes.begin(), m_giftBoxes.end(), [](const GiftBox& box) {
            return box.position.x + 30.0f < 0.0f || box.collected;
        }),
        m_giftBoxes.end()
    );
}
void PowerUpSystem::draw(sf::RenderTarget& target) const {
    for (const auto& box : m_giftBoxes) {
        if (!box.collected) {
            box.draw(target);
        }
    }
}

void PowerUpSystem::spawnGiftBox(float x, float y) {
    GiftBox box;
    box.position = sf::Vector2f(x, y);
    box.hitbox = sf::FloatRect({x, y}, {30.0f, 30.0f});

    float randVal = g_dist01(g_rngPower);

    if (randVal < GameConfig::RATE_SHIELD) {
        box.type = PowerUpType::Shield;
    } 
    else if (randVal < GameConfig::RATE_ENLARGE) {
        box.type = PowerUpType::Enlarge;
    } 
    else {
        box.type = PowerUpType::SpeedBoost;
    }

    box.collected = false;
    m_giftBoxes.push_back(box);
}

void PowerUpSystem::checkCollisions(entities::Bird& bird) {
    sf::FloatRect birdHitbox = bird.getHitbox();

    for (auto& box : m_giftBoxes) {
        if (!box.collected && birdHitbox.findIntersection(box.hitbox).has_value()) {
            box.collected = true; // Đánh dấu hộp quà đã được nhặt
            
          // --- Kích hoạt hiệu ứng dựa theo loại hộp quà mà chim nhặt được ---
            if (box.type == PowerUpType::Shield) {
                bird.setHasShield(true);
                bird.setShieldTimer(10.0f); // Thời gian khiên (ví dụ 10 giây)
            } 
            else if (box.type == PowerUpType::Enlarge) {
                bird.setHasEnlarge(true);
                bird.setEnlargeTimer(10.0f); // Thời gian phóng to (ví dụ 10 giây)
            }
            else if(box.type == PowerUpType::SpeedBoost){
                bird.setHasSpeedBoost(true);
                bird.setSpeedBoostTimer(10.0f);
            }
        }
    }
}

void PowerUpSystem::reset() {
    m_giftBoxes.clear();
}
}