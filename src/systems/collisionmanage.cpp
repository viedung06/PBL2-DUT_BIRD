#include "systems/collisionmanage.h"

namespace systems::collision {

namespace {

bool checkPipeCollisions(const entities::Bird& bird,
                         const datastructures::my_queue<std::unique_ptr<entities::Pipe>>& pipes) {
    const sf::FloatRect birdBox = bird.getHitbox();
    bool hit = false;

    pipes.forEach([&birdBox, &hit](const std::unique_ptr<entities::Pipe>& pipe) {
        if (hit || !pipe) return;

        if (birdBox.findIntersection(pipe->getTopHitbox()).has_value() ||
            birdBox.findIntersection(pipe->getBottomHitbox()).has_value()) {
            hit = true;
        }
    });

    return hit;
}

bool checkGroundCollision(const entities::Bird& bird, const entities::Ground& ground) {
    return bird.getHitbox().findIntersection(ground.getHitbox()).has_value();
}

} // anonymous namespace

bool checkCollisions(entities::Bird& bird,
                     const datastructures::my_queue<std::unique_ptr<entities::Pipe>>& pipes,
                     const entities::Ground& ground) {
    if (bird.isDead()) {
        return false;
    }

    if (checkPipeCollisions(bird, pipes) || checkGroundCollision(bird, ground)) {
        return bird.takeHit();
    }

    return false;
}

} // namespace systems::collision
