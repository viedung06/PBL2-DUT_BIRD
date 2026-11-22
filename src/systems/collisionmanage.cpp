#include "systems/collisionmanage.hpp"
#include "systems/PowerUp.hpp"
#include "systems/ScoreSystem.hpp"
#include "core/AssetManager.hpp"
#include <optional>

namespace systems {

bool CollisionManager::checkCollisions(entities::Bird& bird, 
                                     const datastructures::my_queue<std::unique_ptr<entities::Pipe>>& pipes, 
                                     const entities::Ground& ground) {
    if (bird.isDead()) {
        return false;
    }

    bool hasCollided = false;

    // 1. Kiểm tra va chạm với các ống nước
    if (checkPipeCollisions(bird, pipes)) {
        hasCollided = true;
    }

    // 2. Kiểm tra va chạm với mặt đất
    if (checkGroundCollision(bird, ground)) {
        hasCollided = true;
    }

    // Xử lý mất mạng hoặc trừ khiên
    if (hasCollided) {
        return bird.takeHit();
    }

    return false;
}

bool CollisionManager::checkPipeCollisions(entities::Bird& bird, const datastructures::my_queue<std::unique_ptr<entities::Pipe>>& pipes) {
    sf::FloatRect birdHitbox = bird.getHitbox();
    bool collided = false;

    pipes.forEach([&birdHitbox, &collided](const std::unique_ptr<entities::Pipe>& pipe) {
        if (pipe && !collided) {
            if (birdHitbox.findIntersection(pipe->getTopHitbox()).has_value() || 
                birdHitbox.findIntersection(pipe->getBottomHitbox()).has_value()) {
                collided = true;
            }
        }
    });
    return collided;
}

bool CollisionManager::checkGroundCollision(entities::Bird& bird, const entities::Ground& ground) {
    sf::FloatRect birdHitbox = bird.getHitbox();
    sf::FloatRect groundHitbox = ground.getHitbox();

    if (birdHitbox.findIntersection(groundHitbox).has_value()) {
        return true;
    }

    return false;
}

bool CollisionManager::checkItemCollisions(entities::Bird& bird, 
                                         PowerUpSystem& powerUpSystem, 
                                         ScoreSystem& scoreSystem) {
    if (bird.isDead()) {
        return false;
    }

    sf::FloatRect birdHitbox = bird.getHitbox();
    bool itemCollected = false;

    for (auto& boxPtr : powerUpSystem.getGiftBoxes()) {
        if (boxPtr && !boxPtr->collected && birdHitbox.findIntersection(boxPtr->hitbox).has_value()) {
            boxPtr->collected = true;
            itemCollected = true;

            // Kích hoạt hiệu ứng của hộp quà / CoinItem
            boxPtr->applyEffect(bird, scoreSystem);

            // Phát âm thanh nhận thưởng
            core::AssetManager::getInstance().playSound("point");
        }
    }

    return itemCollected;
}

} // namespace systems
