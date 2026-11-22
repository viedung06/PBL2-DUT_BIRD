#include "core/AssetManager.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>

namespace core {

namespace {

std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n\",");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n\",");
    return str.substr(first, (last - first + 1));
}

} // anonymous namespace

AssetManager& AssetManager::getInstance() {
    static AssetManager instance;
    return instance;
}

AssetManager::AssetManager() {
    createFallbackTexture();
    createFallbackFont();
    loadManifest("assets/data/manifest.json");
}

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

void AssetManager::createFallbackFont() {
    if (m_fallbackFont.openFromFile("assets/fonts/arial.ttf")) {
        m_hasFallbackFont = true;
    } else {
        std::cerr << "[AssetManager WARNING] Failed to load default font assets/fonts/arial.ttf" << std::endl;
    }
}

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

void AssetManager::registerTexturePath(const std::string& key, const std::string& filePath) {
    m_texturePaths[key] = filePath;
}

void AssetManager::registerFontPath(const std::string& key, const std::string& filePath) {
    m_fontPaths[key] = filePath;
}

void AssetManager::registerSoundPath(const std::string& key, const std::string& filePath) {
    m_soundPaths[key] = filePath;
}

void AssetManager::setAlias(const std::string& aliasKey, const std::string& targetKey) {
    m_aliases[aliasKey] = targetKey;
}

std::string AssetManager::resolveKey(const std::string& key) const {
    auto it = m_aliases.find(key);
    if (it != m_aliases.end()) {
        return it->second;
    }
    return key;
}

const sf::Texture& AssetManager::getTexture(const std::string& rawKey) {
    std::string key = resolveKey(rawKey);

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

bool AssetManager::hasTexture(const std::string& key) const {
    std::string resolved = resolveKey(key);
    return (m_textures.find(resolved) != m_textures.end()) ||
           (m_texturePaths.find(resolved) != m_texturePaths.end());
}

bool AssetManager::hasFont(const std::string& key) const {
    return (m_fonts.find(key) != m_fonts.end()) ||
           (m_fontPaths.find(key) != m_fontPaths.end());
}

// ================== AUDIO IMPLEMENTATION ==================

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

float AssetManager::getEffectiveVolume() const {
    if (m_isMuted) return 0.0f;
    return (m_masterVolume / 100.0f) * (m_sfxVolume / 100.0f) * 100.0f;
}

void AssetManager::updateChannelVolumes() {
    float effVol = getEffectiveVolume();
    for (auto& ch : m_audioChannels) {
        if (ch.sound) {
            ch.sound->setVolume(effVol);
        }
    }
}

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

    targetChannel->currentKey = key;
    targetChannel->sound->setVolume(getEffectiveVolume());
    targetChannel->sound->play();
}

void AssetManager::stopSound(const std::string& key) {
    for (auto& ch : m_audioChannels) {
        if (ch.sound && ch.currentKey == key && ch.sound->getStatus() == sf::Sound::Status::Playing) {
            ch.sound->stop();
        }
    }
}

void AssetManager::stopAllSounds() {
    for (auto& ch : m_audioChannels) {
        if (ch.sound) {
            ch.sound->stop();
        }
    }
}

void AssetManager::setMasterVolume(float volume) {
    m_masterVolume = std::clamp(volume, 0.0f, 100.0f);
    updateChannelVolumes();
}

void AssetManager::setSfxVolume(float volume) {
    m_sfxVolume = std::clamp(volume, 0.0f, 100.0f);
    updateChannelVolumes();
}

void AssetManager::setMuted(bool muted) {
    m_isMuted = muted;
    updateChannelVolumes();
}

void AssetManager::toggleMute() {
    setMuted(!m_isMuted);
}

void AssetManager::clear() {
    stopAllSounds();
    m_textures.clear();
    m_fonts.clear();
    m_soundBuffers.clear();
    m_audioChannels.clear();
}

} // namespace core

