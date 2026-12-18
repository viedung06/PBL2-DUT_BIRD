#ifndef PIPE_SPAWNER_SYSTEM_HPP
#define PIPE_SPAWNER_SYSTEM_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <functional>
#include "entities/Pipe.h"
#include "core/GameConfig.h"
#include "datastructures/my_queue.h"
namespace systems {

/**
 * @brief Hệ thống quản lý vòng đời của các chướng ngại vật Pipe (SFML 3.x / 3.1).
 * 
 * 
 * - Cung cấp giao diện kiểm tra va chạm tập trung và kiểm tra tính điểm khi chim vượt qua ống.
 */
class PipeSpawnerSystem {

    private:
        void spawnPipe();

    
        datastructures::my_queue<std::unique_ptr<entities::Pipe>> m_pipesQueue;
        float m_spawnInterval{GameConfig::PIPE_SPAWN_INTERVAL};
        float m_spawnTimer{0.0f};
        bool m_isPaused{false};
        std::function<void(const entities::Pipe&)> m_onPipeSpawned;
    public:
        explicit PipeSpawnerSystem(float spawnInterval = GameConfig::PIPE_SPAWN_INTERVAL);
        ~PipeSpawnerSystem() = default;

        // Ngăn chặn copy để quản lý tài nguyên unique_ptr an toàn
        PipeSpawnerSystem(const PipeSpawnerSystem&) = delete;
        PipeSpawnerSystem& operator=(const PipeSpawnerSystem&) = delete;

        PipeSpawnerSystem(PipeSpawnerSystem&&) noexcept = default;
        PipeSpawnerSystem& operator=(PipeSpawnerSystem&&) noexcept = default;

        // Cập nhật timer, sinh ống mới, di chuyển ống và xóa ống ra khỏi màn hình
        void update(float dt,float speed = GameConfig::PIPE_SPEED);

        // Vẽ toàn bộ các cặp ống lên target
        void draw(sf::RenderTarget& target, sf::RenderStates states = sf::RenderStates::Default);

        // Kiểm tra nếu chim vừa vượt qua một ống chưa được tính điểm (trả về true để cộng điểm)
        bool checkPassedPipe(float birdX);

        // Điều khiển trạng thái
        void setPaused(bool paused);
        void reset();
        void setOnPipeSpawned(std::function<void(const entities::Pipe&)> callback);

        // Truy xuất danh sách ống phục vụ test hoặc render mở rộng
        const datastructures::my_queue<std::unique_ptr<entities::Pipe>>& getPipes() const;
        datastructures::my_queue<std::unique_ptr<entities::Pipe>>& getPipes();


};

} // namespace systems

#endif // PIPE_SPAWNER_SYSTEM_HPP