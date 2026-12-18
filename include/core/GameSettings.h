#ifndef GAME_SETTINGS_HPP
#define GAME_SETTINGS_HPP

#include <string>

namespace core {

/**
 * @brief Quản lý cài đặt người dùng (độ khó, skin hộp quà đã chọn, âm lượng, mute)
 */
class GameSettings {
    public:
        static GameSettings& getInstance();

        GameSettings(const GameSettings&) = delete;
        GameSettings& operator=(const GameSettings&) = delete;

        void load(const std::string& path = "assets/data/settings.json");
        void save(const std::string& path = "assets/data/settings.json");

        void cycleGiftSkin();
        void cycleBackground();
        void toggleMuteAndSave();

        std::string difficulty{"normal"};
        std::string giftSkin{"gift.classic"};
        std::string backgroundTheme{"background.city_dusk"};
        float masterVolume{100.0f};
        float sfxVolume{100.0f};
        bool muted{false};

    private:
        GameSettings();
        ~GameSettings() = default;
};

} // namespace core

#endif 

