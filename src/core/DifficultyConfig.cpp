#include "core/DifficultyConfig.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>

namespace core {

namespace {

// xóa khoảng trắng, dấu ngoặc kép và dấu phẩy thừa ở hai đầu chuỗi
std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n\",");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n\",");
    return str.substr(first, (last - first + 1));
}

} // anonymous namespace

// trả về thể hiện duy nhất của bộ quản lý độ khó
DifficultyManager& DifficultyManager::getInstance() {
    static DifficultyManager instance;
    return instance;
}

DifficultyManager::DifficultyManager() {
    // Cài đặt mặc định nếu không nạp được file
    m_presets = {
        {"easy", "EASY", 160.0f, 150.0f, 1.8f, 0.20f, 1},
        {"normal", "NORMAL", 140.0f, 180.0f, 1.5f, 0.10f, 1},
        {"hard", "HARD", 120.0f, 220.0f, 1.2f, 0.05f, 2}
    };
    m_fallbackPreset = m_presets[1];
    loadFromFile("assets/data/difficulty.json");
}

// đọc danh sách cấu hình các mức độ khó từ tệp
bool DifficultyManager::loadFromFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "[DifficultyManager WARNING] Could not open " << path << ", using default presets." << std::endl;
        return false;
    }

    std::string line;
    std::vector<DifficultyPreset> loadedPresets;
    DifficultyPreset current;
    bool inPreset = false;

    while (std::getline(file, line)) {
        std::string trimmed = line;
        size_t start = trimmed.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) continue;
        trimmed = trimmed.substr(start);

        if (trimmed.find("\"default_difficulty\"") != std::string::npos) {
            size_t colon = trimmed.find(':');
            if (colon != std::string::npos) {
                m_currentDifficultyId = trim(trimmed.substr(colon + 1));
            }
            continue;
        }

        if (trimmed.find('{') != std::string::npos && trimmed.find("\"presets\"") == std::string::npos) {
            current = DifficultyPreset{};
            inPreset = true;
            continue;
        }

        if (trimmed.find('}') != std::string::npos && inPreset) {
            if (!current.id.empty()) {
                loadedPresets.push_back(current);
            }
            inPreset = false;
            continue;
        }

        if (inPreset) {
            size_t colon = trimmed.find(':');
            if (colon != std::string::npos) {
                std::string key = trim(trimmed.substr(0, colon));
                std::string val = trim(trimmed.substr(colon + 1));

                try {
                    if (key == "id") current.id = val;
                    else if (key == "name") current.name = val;
                    else if (key == "gapSize") current.gapSize = std::stof(val);
                    else if (key == "pipeSpeed") current.pipeSpeed = std::stof(val);
                    else if (key == "spawnInterval") current.spawnInterval = std::stof(val);
                    else if (key == "rateGift") current.rateGift = std::stof(val);
                    else if (key == "scoreMultiplier") current.scoreMultiplier = std::stoi(val);
                } catch (...) {
                    // Bỏ qua lỗi parse từng giá trị lẻ
                }
            }
        }
    }

    if (!loadedPresets.empty()) {
        m_presets = std::move(loadedPresets);
    }

    return true;
}

// lấy thông số cấu hình của độ khó đang chọn
const DifficultyPreset& DifficultyManager::getCurrentPreset() const {
    return getPreset(m_currentDifficultyId);
}
// tìm và lấy thông tin cấu hình độ khó dựa trên ID được truyền vào
const DifficultyPreset& DifficultyManager::getPreset(const std::string& id) const {
    for (const auto& preset : m_presets) {
        if (preset.id == id) {
            return preset;
        }
    }
    return m_fallbackPreset;
}

// chỉnh sửa độ khó theo ID
void DifficultyManager::setDifficulty(const std::string& id) {
    for (const auto& preset : m_presets) {
        if (preset.id == id) {
            m_currentDifficultyId = id;
            return;
        }
    }
    std::cerr << "[DifficultyManager WARNING] Unknown difficulty: " << id << std::endl;
}

// Chuyển độ khó sang mức tiếp theo
void DifficultyManager::cycleDifficulty() {
    if (m_presets.empty()) return;
    for (size_t i = 0; i < m_presets.size(); ++i) {
        if (m_presets[i].id == m_currentDifficultyId) {
            size_t nextIdx = (i + 1) % m_presets.size();
            m_currentDifficultyId = m_presets[nextIdx].id;
            return;
        }
    }
    m_currentDifficultyId = m_presets[0].id;
}

// lấy mã định danh độ khó đang chọn
const std::string& DifficultyManager::getCurrentDifficultyId() const {
    return m_currentDifficultyId;
}

// lấy danh sách toàn bộ các mức độ khó hiện có
const std::vector<DifficultyPreset>& DifficultyManager::getAllPresets() const {
    return m_presets;
}

} // namespace core

