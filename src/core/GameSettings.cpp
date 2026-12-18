#include "core/GameSettings.h"
#include "core/AssetManager.h"
#include <fstream>
#include <iostream>
#include <sstream>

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

// trả về thể hiện duy nhất của lớp cài đặt
GameSettings& GameSettings::getInstance() {
    static GameSettings instance;
    return instance;
}

GameSettings::GameSettings() {
    load("assets/data/settings.json");
}

// Mở path và gán giá trị vào setting
void GameSettings::load(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return; // Sử dụng giá trị mặc định
    }

    std::string line;
    while (std::getline(file, line)) {
        size_t colon = line.find(':');
        if (colon != std::string::npos) {                   // npos giá trị đặc biệt biểu thị không tìm thấy ký tự cần tìm
            std::string key = trim(line.substr(0, colon));  //substr lấy đến vị trí trước 'colon' 
            std::string val = trim(line.substr(colon + 1)); // trim dùng để loại bỏ khoảng trắng đầu cuối

            try {
                if (key == "difficulty") difficulty = val;
                else if (key == "giftSkin") giftSkin = val;
                else if (key == "backgroundTheme") backgroundTheme = val;
                else if (key == "masterVolume") masterVolume = std::stof(val); //stof : string to float
                else if (key == "sfxVolume") sfxVolume = std::stof(val);
                else if (key == "muted") muted = (val == "true" || val == "1");
            } catch (...) {
            }
        }
    }
}

// ghi toàn bộ cài đặt hiện tại xuống tệp
void GameSettings::save(const std::string& path) {
    std::ofstream file(path);       // đọc dữ liệu từ file có đường dẫn path
    if (!file.is_open()) {
        std::cerr << "[GameSettings WARNING] Could not save to " << path << std::endl;
        return;
    }

    // Ghi dữ liệu vào file JSON
    file << "{\n";
    file << "  \"difficulty\": \"" << difficulty << "\",\n";
    file << "  \"giftSkin\": \"" << giftSkin << "\",\n";
    file << "  \"backgroundTheme\": \"" << backgroundTheme << "\",\n";
    file << "  \"masterVolume\": " << masterVolume << ",\n";
    file << "  \"sfxVolume\": " << sfxVolume << ",\n";
    file << "  \"muted\": " << (muted ? "true" : "false") << "\n";
    file << "}\n";
}

// chuyển đổi tuần tự giữa các giao diện hộp quà và lưu lại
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

// chuyển đổi qua lại giữa hình nền mặc định và hình nền trường Bách khoa
void GameSettings::cycleBackground() {
    if (backgroundTheme == "background.city_dusk") {
        backgroundTheme = "background.dut";
    } else {
        backgroundTheme = "background.city_dusk";
    }
    save();
}

// bật hoặc tắt âm thanh rồi lưu trạng thái xuống tệp
void GameSettings::toggleMuteAndSave() {
    auto& am = AssetManager::getInstance();
    am.toggleMute();
    muted = am.isMuted();
    save();
}

} // namespace core

