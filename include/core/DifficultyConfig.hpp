#ifndef DIFFICULTY_CONFIG_HPP
#define DIFFICULTY_CONFIG_HPP

#include <string>
#include <vector>

namespace core {

struct DifficultyPreset {
    std::string id{"normal"};
    std::string name{"NORMAL"};
    float gapSize{140.0f};
    float pipeSpeed{180.0f};
    float spawnInterval{1.5f};
    float rateGift{0.10f};
    int scoreMultiplier{1};
};

class DifficultyManager {
public:
    static DifficultyManager& getInstance();

    DifficultyManager(const DifficultyManager&) = delete;
    DifficultyManager& operator=(const DifficultyManager&) = delete;

    bool loadFromFile(const std::string& path = "assets/data/difficulty.json");

    const DifficultyPreset& getCurrentPreset() const;
    const DifficultyPreset& getPreset(const std::string& id) const;
    void setDifficulty(const std::string& id);
    void cycleDifficulty();

    const std::string& getCurrentDifficultyId() const { return m_currentDifficultyId; }
    const std::vector<DifficultyPreset>& getAllPresets() const { return m_presets; }

private:
    DifficultyManager();
    ~DifficultyManager() = default;

private:
    std::vector<DifficultyPreset> m_presets;
    std::string m_currentDifficultyId{"normal"};
    DifficultyPreset m_fallbackPreset;
};

} // namespace core

#endif // DIFFICULTY_CONFIG_HPP

