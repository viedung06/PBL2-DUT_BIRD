#pragma once
#include <vector>
#include <memory>
#include "entities/Bird.hpp"
#include "entities/Pipe.hpp"
#include "entities/Ground.hpp"
#include "datastructures/my_queue.hpp"

namespace systems {

class PowerUpSystem;
class ScoreSystem;

class CollisionManager {
public:
    CollisionManager() = default;
    ~CollisionManager() = default;

    // Kiểm tra toàn bộ va chạm gây chết/thương tích (Chim vs Ống nước & Chim vs Mặt đất)
    // Trả về true nếu chim thực sự chết (Game Over), false nếu vẫn sống (hoặc vừa vỡ khiên)
    static bool checkCollisions(entities::Bird& bird, 
                         const datastructures::my_queue<std::unique_ptr<entities::Pipe>>& pipes, 
                         const entities::Ground& ground);

    // Kiểm tra va chạm giữa Chim và các Item / Hộp quà (kể cả CoinItem)
    // Trả về true nếu có item được thu thập (để cập nhật lại UI điểm số)
    static bool checkItemCollisions(entities::Bird& bird, 
                                   PowerUpSystem& powerUpSystem, 
                                   ScoreSystem& scoreSystem);

private:
    static bool checkPipeCollisions(entities::Bird& bird, const datastructures::my_queue<std::unique_ptr<entities::Pipe>>& pipes);
    static bool checkGroundCollision(entities::Bird& bird, const entities::Ground& ground);
};

} // namespace systems
