#ifndef GAME_SETTINGS_HPP
#define GAME_SETTINGS_HPP

#include <string>

namespace core {

/**
 * @brief Quản lý cài đặt người dùng (skin hộp quà, hình nền, trạng thái tắt âm)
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

        std::string giftSkin{"gift.classic"};
        std::string backgroundTheme{"background.city_dusk"};
        bool muted{false};

    private:
        GameSettings();
        ~GameSettings() = default;
};

} // namespace core

#endif 

