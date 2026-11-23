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

void PipeSpawnerSystem::setOnPipeSpawned(std::function<void(const entities::Pipe&)> callback) {
    m_onPipeSpawned = std::move(callback);
}

void PipeSpawnerSystem::draw(sf::RenderTarget& target, sf::RenderStates /*states*/) {
    m_pipesQueue.forEach([&target](std::unique_ptr<entities::Pipe>& pipe) {
        if (pipe) {
            pipe->render(target);
        }
    });
}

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

void PipeSpawnerSystem::setPaused(bool paused) {
    m_isPaused = paused;
}

void PipeSpawnerSystem::reset() {
    m_pipesQueue.clear();
    m_spawnTimer = 0.0f;
    m_isPaused = false;
}

const datastructures::my_queue<std::unique_ptr<entities::Pipe>>& PipeSpawnerSystem::getPipes() const {
    return m_pipesQueue;
}

datastructures::my_queue<std::unique_ptr<entities::Pipe>>& PipeSpawnerSystem::getPipes() {
    return m_pipesQueue;
}

} // namespace systems
