#ifndef COLLISION_MANAGE_H
#define COLLISION_MANAGE_H

#include <memory>
#include "entities/Bird.h"
#include "entities/Pipe.h"
#include "entities/Ground.h"
#include "datastructures/my_queue.h"

namespace systems::collision {

// Kiểm tra toàn bộ va chạm gây chết/thương tích (Chim vs Ống nước & Chim vs Mặt đất)
// Trả về true nếu chim thực sự chết (Game Over), false nếu vẫn sống (hoặc vừa vỡ khiên)
bool checkCollisions(entities::Bird& bird,
                     const datastructures::my_queue<std::unique_ptr<entities::Pipe>>& pipes,
                     const entities::Ground& ground);

} // namespace systems::collision

#endif // COLLISION_MANAGE_H
