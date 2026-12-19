#include "core/AssetManager.h"
#include <fstream>
#include <iostream>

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

// trả về thể hiện duy nhất của bộ quản lý tài nguyên
AssetManager& AssetManager::getInstance() {
    static AssetManager instance;
    return instance;
}

AssetManager::AssetManager() {
    createFallbackTexture();
    createFallbackFont();
    loadManifest("assets/data/manifest.json");
}

// tạo ảnh dự phòng dạng ô bàn cờ khi không nạp được ảnh thật
void AssetManager::createFallbackTexture() {
    const unsigned int width = 16;
    const unsigned int height = 16;
    std::vector<std::uint8_t> pixels(width * height * 4);

    for (unsigned int y = 0; y < height; ++y) {
        for (unsigned int x = 0; x < width; ++x) {
            size_t idx = (y * width + x) * 4;
            bool isMagenta = ((x / 8) + (y / 8)) % 2 == 0;
            pixels[idx + 0] = isMagenta ? 255 : 0;
            pixels[idx + 1] = 0;
            pixels[idx + 2] = isMagenta ? 255 : 0;
            pixels[idx + 3] = 255;
        }
    }

    if (!m_fallbackTexture.resize({width, height})) {
        std::cerr << "[AssetManager WARNING] Failed to create fallback texture!" << std::endl;
        return;
    }
    m_fallbackTexture.update(pixels.data());
}

// nạp phông chữ dự phòng mặc định
void AssetManager::createFallbackFont() {
    if (!m_fallbackFont.openFromFile("assets/fonts/arial.ttf")) {
        std::cerr << "[AssetManager WARNING] Failed to load default font assets/fonts/arial.ttf" << std::endl;
    }
}

// đọc danh sách đường dẫn ảnh, âm thanh và phông chữ từ tệp cấu hình
bool AssetManager::loadManifest(const std::string& manifestPath) {
    std::ifstream file(manifestPath);
    if (!file.is_open()) {
        std::cerr << "[AssetManager WARNING] Could not open manifest: " << manifestPath << std::endl;
        return false;
    }

    std::string line;
    std::string currentSection = "";

    while (std::getline(file, line)) {
        std::string trimmed = line;
        size_t start = trimmed.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) continue;
        trimmed = trimmed.substr(start);

        if (trimmed.find("\"textures\"") != std::string::npos) {
            currentSection = "textures";
            continue;
        } else if (trimmed.find("\"sounds\"") != std::string::npos) {
            currentSection = "sounds";
            continue;
        } else if (trimmed.find("\"fonts\"") != std::string::npos) {
            currentSection = "fonts";
            continue;
        }

        size_t colon = trimmed.find(':');
        if (colon != std::string::npos) {
            std::string key = trim(trimmed.substr(0, colon));
            std::string path = trim(trimmed.substr(colon + 1));

            if (!key.empty() && !path.empty()) {
                if (currentSection == "textures") {
                    registerTexturePath(key, path);
                } else if (currentSection == "fonts") {
                    registerFontPath(key, path);
                } else if (currentSection == "sounds") {
                    registerSoundPath(key, path);
                }
            }
        }
    }

    return true;
}

// lưu đường dẫn tệp ảnh theo mã khóa
void AssetManager::registerTexturePath(const std::string& key, const std::string& filePath) {
    m_texturePaths[key] = filePath;
}

// lưu đường dẫn tệp phông chữ theo mã khóa
void AssetManager::registerFontPath(const std::string& key, const std::string& filePath) {
    m_fontPaths[key] = filePath;
}

// lưu đường dẫn tệp âm thanh theo mã khóa
void AssetManager::registerSoundPath(const std::string& key, const std::string& filePath) {
    m_soundPaths[key] = filePath;
}

// lấy ảnh từ bộ nhớ đệm hoặc nạp từ tệp khi cần
const sf::Texture& AssetManager::getTexture(const std::string& key) {
    auto it = m_textures.find(key);
    if (it != m_textures.end()) {
        return it->second;
    }

    auto pathIt = m_texturePaths.find(key);
    if (pathIt == m_texturePaths.end()) {
        std::cerr << "[AssetManager WARNING] Texture key not found: " << key << ", using fallback." << std::endl;
        return m_fallbackTexture;
    }

    sf::Texture texture;
    if (!texture.loadFromFile(pathIt->second)) {
        std::cerr << "[AssetManager WARNING] Failed to load texture file: " << pathIt->second << ", using fallback." << std::endl;
        return m_fallbackTexture;
    }

    auto inserted = m_textures.emplace(key, std::move(texture));
    return inserted.first->second;
}

// lấy phông chữ từ bộ nhớ đệm hoặc nạp từ tệp
const sf::Font& AssetManager::getFont(const std::string& key) {
    auto it = m_fonts.find(key);
    if (it != m_fonts.end()) {
        return it->second;
    }

    auto pathIt = m_fontPaths.find(key);
    if (pathIt == m_fontPaths.end()) {
        std::cerr << "[AssetManager WARNING] Font key not found: " << key << ", using fallback." << std::endl;
        return m_fallbackFont;
    }

    sf::Font font;
    if (!font.openFromFile(pathIt->second)) {
        std::cerr << "[AssetManager WARNING] Failed to open font file: " << pathIt->second << ", using fallback." << std::endl;
        return m_fallbackFont;
    }

    auto inserted = m_fonts.emplace(key, std::move(font));
    return inserted.first->second;
}

// ================== AUDIO IMPLEMENTATION ==================

// lấy bộ đệm âm thanh từ bộ nhớ hoặc nạp từ tệp
const sf::SoundBuffer* AssetManager::getSoundBuffer(const std::string& key) {
    auto it = m_soundBuffers.find(key);
    if (it != m_soundBuffers.end()) {
        return &it->second;
    }

    auto pathIt = m_soundPaths.find(key);
    if (pathIt == m_soundPaths.end()) {
        std::cerr << "[AssetManager WARNING] Sound key not registered: " << key << std::endl;
        return nullptr;
    }

    sf::SoundBuffer buffer;
    if (!buffer.loadFromFile(pathIt->second)) {
        std::cerr << "[AssetManager WARNING] Failed to load audio file: " << pathIt->second << std::endl;
        return nullptr;
    }

    auto inserted = m_soundBuffers.emplace(key, std::move(buffer));
    return &inserted.first->second;
}

// cập nhật âm lượng cho toàn bộ các kênh đang phát
void AssetManager::updateChannelVolumes() {
    const float volume = m_isMuted ? 0.0f : 100.0f;
    for (auto& ch : m_audioChannels) {
        if (ch.sound) {
            ch.sound->setVolume(volume);
        }
    }
}

// phát âm thanh qua kênh rảnh hoặc thay thế kênh cũ nhất
void AssetManager::playSound(const std::string& key) {
    const sf::SoundBuffer* buffer = getSoundBuffer(key);
    if (!buffer) return;

    AudioChannel* targetChannel = nullptr;
    for (auto& ch : m_audioChannels) {
        if (ch.sound && ch.sound->getStatus() == sf::Sound::Status::Stopped) {
            targetChannel = &ch;
            break;
        }
    }

    if (!targetChannel && m_audioChannels.size() < MAX_CHANNELS) {
        m_audioChannels.emplace_back();
        targetChannel = &m_audioChannels.back();
        targetChannel->sound = std::make_unique<sf::Sound>(*buffer);
    }

    if (!targetChannel) {
        targetChannel = &m_audioChannels[m_nextChannelIdx];
        m_nextChannelIdx = (m_nextChannelIdx + 1) % MAX_CHANNELS;
    }

    if (!targetChannel->sound) {
        targetChannel->sound = std::make_unique<sf::Sound>(*buffer);
    } else {
        targetChannel->sound->setBuffer(*buffer);
    }

    targetChannel->sound->setVolume(m_isMuted ? 0.0f : 100.0f);
    targetChannel->sound->play();
}

// bật hoặc tắt trạng thái im lặng của âm thanh
void AssetManager::setMuted(bool muted) {
    m_isMuted = muted;
    updateChannelVolumes();
}

// đảo ngược trạng thái bật tắt âm thanh
void AssetManager::toggleMute() {
    setMuted(!m_isMuted);
}

// kiểm tra xem âm thanh có đang bị tắt hay không
bool AssetManager::isMuted() const {
    return m_isMuted;
}

} // namespace core

