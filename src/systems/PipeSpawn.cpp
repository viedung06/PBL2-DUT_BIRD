#include "systems/PipeSpawn.h"
#include "entities/MovingPipe.h"
#include "core/DifficultyConfig.h"
#include <random>

namespace systems {

namespace {
std::random_device g_rd;
std::mt19937 g_rng(g_rd());
std::uniform_real_distribution<float> g_dist01(0.0f, 1.0f);
}

PipeSpawnerSystem::PipeSpawnerSystem(float spawnInterval)
    : m_spawnInterval(spawnInterval),
      m_spawnTimer(0.0f),
      m_isPaused(false) {
}

// cập nhật bộ đếm sinh ống, di chuyển ống và xóa ống đã ra khỏi màn hình
void PipeSpawnerSystem::update(float dt, float speed) {
    if (m_isPaused) {
        return;
    }

    const auto& preset = core::DifficultyManager::getInstance().getCurrentPreset();
    float activeInterval = preset.spawnInterval;

    m_spawnTimer += dt;
    if (m_spawnTimer >= activeInterval) {
        m_spawnTimer = 0.0f;
        spawnPipe();
    }

    m_pipesQueue.forEach([dt, speed](std::unique_ptr<entities::Pipe>& pipe) {
        if (pipe) {
            pipe->update(dt, speed);
        }
    });

    while (!m_pipesQueue.empty() && m_pipesQueue.front() && m_pipesQueue.front()->isOffScreen()) {
        m_pipesQueue.pop();
    }
}

// tạo mới một cặp ống thường hoặc ống di động rồi đưa vào hàng đợi
void PipeSpawnerSystem::spawnPipe() {
    const float startX = static_cast<float>(GameConfig::WINDOW_WIDTH) + 20.0f;

    std::uniform_real_distribution<float> dist(GameConfig::PIPE_MIN_GAP_Y, GameConfig::PIPE_MAX_GAP_Y);
    const float gapY = dist(g_rng);

    const auto& preset = core::DifficultyManager::getInstance().getCurrentPreset();
    const std::string& diffId = core::DifficultyManager::getInstance().getCurrentDifficultyId();

    // Tỉ lệ xuất hiện ống dao động MovingPipe theo độ khó
    float movingPipeRate = 0.30f;
    float amplitude = 28.0f;
    float frequency = 2.0f;

    if (diffId == "easy") {
        movingPipeRate = 0.15f;
        amplitude = 22.0f;
        frequency = 1.6f;
    } else if (diffId == "hard") {
        movingPipeRate = 0.55f;
        amplitude = 34.0f;
        frequency = 2.4f;
    }

    std::unique_ptr<entities::Pipe> newPipe;

    if (g_dist01(g_rng) < movingPipeRate) {
        // Sinh MovingPipe dao động trục Y
        newPipe = std::make_unique<entities::MovingPipe>(startX, gapY, preset.gapSize, GameConfig::PIPE_WIDTH, amplitude, frequency);
    } else {
        // Sinh ống cố định thông thường
        newPipe = std::make_unique<entities::Pipe>(startX, gapY, preset.gapSize, GameConfig::PIPE_WIDTH);
    }

    if (m_onPipeSpawned) {
        m_onPipeSpawned(*newPipe);
    }

    m_pipesQueue.push(std::move(newPipe));
}

// gán hàm báo tin mỗi khi sinh ra một cặp ống mới
void PipeSpawnerSystem::setOnPipeSpawned(std::function<void(const entities::Pipe&)> callback) {
    m_onPipeSpawned = std::move(callback);
}

// vẽ toàn bộ các cặp ống đang có trong hàng đợi
void PipeSpawnerSystem::draw(sf::RenderTarget& target, sf::RenderStates /*states*/) {
    m_pipesQueue.forEach([&target](std::unique_ptr<entities::Pipe>& pipe) {
        if (pipe) {
            pipe->render(target);
        }
    });
}

// kiểm tra chim đã vượt qua ống nào chưa được tính điểm hay chưa
bool PipeSpawnerSystem::checkPassedPipe(float birdX) {
    bool passedAny = false;
    m_pipesQueue.forEach([birdX, &passedAny](std::unique_ptr<entities::Pipe>& pipe) {
        if (pipe && !pipe->isPassed() && birdX > pipe->getX() + pipe->getWidth()) {
            pipe->setPassed(true);
            passedAny = true;
        }
    });
    return passedAny;
}

// tạm dừng hoặc tiếp tục sinh và di chuyển ống
void PipeSpawnerSystem::setPaused(bool paused) {
    m_isPaused = paused;
}

// xóa toàn bộ ống và đặt lại bộ đếm thời gian
void PipeSpawnerSystem::reset() {
    m_pipesQueue.clear();
    m_spawnTimer = 0.0f;
    m_isPaused = false;
}

// lấy hàng đợi ống ở chế độ chỉ đọc
const datastructures::my_queue<std::unique_ptr<entities::Pipe>>& PipeSpawnerSystem::getPipes() const {
    return m_pipesQueue;
}

// lấy hàng đợi ống để chỉnh sửa
datastructures::my_queue<std::unique_ptr<entities::Pipe>>& PipeSpawnerSystem::getPipes() {
    return m_pipesQueue;
}

} // namespace systems
