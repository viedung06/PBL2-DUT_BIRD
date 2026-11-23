#include "core/GameSettings.h"
#include "core/AssetManager.h"
#include <fstream>
#include <iostream>
#include <sstream>

namespace core {

namespace {

std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n\",");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n\",");
    return str.substr(first, (last - first + 1));
}

} // anonymous namespace

GameSettings& GameSettings::getInstance() {
    static GameSettings instance;
    return instance;
}

GameSettings::GameSettings() {
    load("assets/data/settings.json");
}

void GameSettings::load(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return; // Sử dụng giá trị mặc định
    }

    std::string line;
    while (std::getline(file, line)) {
        size_t colon = line.find(':');
        if (colon != std::string::npos) {
            std::string key = trim(line.substr(0, colon));
            std::string val = trim(line.substr(colon + 1));

            try {
                if (key == "difficulty") difficulty = val;
                else if (key == "giftSkin") giftSkin = val;
                else if (key == "backgroundTheme") backgroundTheme = val;
                else if (key == "masterVolume") masterVolume = std::stof(val);
                else if (key == "sfxVolume") sfxVolume = std::stof(val);
                else if (key == "muted") muted = (val == "true" || val == "1");
            } catch (...) {
            }
        }
    }
}

void GameSettings::save(const std::string& path) {
    std::ofstream file(path);
    if (!file.is_open()) {
        std::cerr << "[GameSettings WARNING] Could not save to " << path << std::endl;
        return;
    }

    file << "{\n";
    file << "  \"difficulty\": \"" << difficulty << "\",\n";
    file << "  \"giftSkin\": \"" << giftSkin << "\",\n";
    file << "  \"backgroundTheme\": \"" << backgroundTheme << "\",\n";
    file << "  \"masterVolume\": " << masterVolume << ",\n";
    file << "  \"sfxVolume\": " << sfxVolume << ",\n";
    file << "  \"muted\": " << (muted ? "true" : "false") << "\n";
    file << "}\n";
}

void GameSettings::cycleGiftSkin() {
    if (giftSkin == "gift.classic") {
        giftSkin = "gift.cyber";
    } else if (giftSkin == "gift.cyber") {
        giftSkin = "gift.mystery";
    } else {
        giftSkin = "gift.classic";
    }
    save();
}

void GameSettings::cycleBackground() {
    if (backgroundTheme == "background.city_dusk") {
        backgroundTheme = "background.dut";
    } else {
        backgroundTheme = "background.city_dusk";
    }
    save();
}

void GameSettings::toggleMuteAndSave() {
    auto& am = AssetManager::getInstance();
    am.toggleMute();
    muted = am.isMuted();
    save();
}

} // namespace core

