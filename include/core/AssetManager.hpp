#ifndef ASSET_MANAGER_HPP
#define ASSET_MANAGER_HPP

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "datastructures/my_hash_map.hpp"
#include <string>
#include <vector>
#include <memory>

namespace core {

/**
 * @brief Quản lý tập trung toàn bộ tài nguyên game: Textures, Fonts và Sounds.
 * - Hỗ trợ nạp cấu hình data-driven từ manifest.json.
 * - Tự động tạo texture/font fallback khi thiếu file, không gây crash.
 * - Tích hợp Audio Pool đa kênh giúp âm thanh (flap, point, hit...) không bị cắt khi phát liên tục.
 * - Quản lý âm lượng, mute và alias skin/theme.
 */
class AssetManager {
public:
    static AssetManager& getInstance();

    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;

    // Nạp manifest tài nguyên tổng hợp
    bool loadManifest(const std::string& manifestPath = "assets/data/manifest.json");

    // ================== TEXTURE & FONT ==================
    const sf::Texture& getTexture(const std::string& key);
    const sf::Font& getFont(const std::string& key = "main");
    bool hasTexture(const std::string& key) const;
    bool hasFont(const std::string& key) const;

    void registerTexturePath(const std::string& key, const std::string& filePath);
    void registerFontPath(const std::string& key, const std::string& filePath);
    void setAlias(const std::string& aliasKey, const std::string& targetKey);
    std::string resolveKey(const std::string& key) const;

    // ================== AUDIO & SOUNDS ==================
    void registerSoundPath(const std::string& key, const std::string& filePath);
    const sf::SoundBuffer* getSoundBuffer(const std::string& key);
    void playSound(const std::string& key);
    void stopSound(const std::string& key);
    void stopAllSounds();

    void setMasterVolume(float volume);
    void setSfxVolume(float volume);
    void setMuted(bool muted);
    void toggleMute();
    float getMasterVolume() const { return m_masterVolume; }
    float getSfxVolume() const { return m_sfxVolume; }
    bool isMuted() const { return m_isMuted; }

    void clear();

private:
    AssetManager();
    ~AssetManager() = default;

    void createFallbackTexture();
    void createFallbackFont();
    float getEffectiveVolume() const;
    void updateChannelVolumes();

private:
    // Textures & Fonts
    datastructures::my_hash_map<std::string, std::string> m_texturePaths;
    datastructures::my_hash_map<std::string, std::string> m_fontPaths;
    datastructures::my_hash_map<std::string, std::string> m_aliases;

    datastructures::my_hash_map<std::string, sf::Texture> m_textures;
    datastructures::my_hash_map<std::string, sf::Font> m_fonts;

    sf::Texture m_fallbackTexture;
    sf::Font m_fallbackFont;
    bool m_hasFallbackFont{false};

    // Sounds
    datastructures::my_hash_map<std::string, std::string> m_soundPaths;
    datastructures::my_hash_map<std::string, sf::SoundBuffer> m_soundBuffers;

    struct AudioChannel {
        std::unique_ptr<sf::Sound> sound;
        std::string currentKey;
    };
    std::vector<AudioChannel> m_audioChannels;
    static constexpr size_t MAX_CHANNELS = 16;
    size_t m_nextChannelIdx{0};

    float m_masterVolume{100.0f};
    float m_sfxVolume{100.0f};
    bool m_isMuted{false};
};

} // namespace core

#endif // ASSET_MANAGER_HPP

