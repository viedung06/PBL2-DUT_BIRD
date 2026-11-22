#include "systems/ScoreSystem.hpp"
#include <fstream>
#include <iostream>
#include <algorithm>

namespace systems {

std::string ScoreSystem::getFilePathForDifficulty(const std::string& diffId) {
    return "assets/highscores_" + diffId + ".txt";
}

ScoreSystem::ScoreSystem(const std::string& difficultyId)
    : m_difficultyId(difficultyId),
      m_filePath(getFilePathForDifficulty(difficultyId)) {
    loadScores();
}

void ScoreSystem::setDifficulty(const std::string& difficultyId) {
    m_difficultyId = difficultyId;
    m_filePath = getFilePathForDifficulty(difficultyId);
    m_currentScore = 0;
    loadScores();
}

void ScoreSystem::addScore(int points) {
    if (points > 0) {
        m_currentScore += points;
    }
}

int ScoreSystem::getCurrentScore() const noexcept {
    return m_currentScore;
}

int ScoreSystem::getHighScore() const noexcept {
    if (!m_topScores.empty()) {
        return std::max(m_topScores.front(), m_currentScore);
    }
    return m_currentScore;
}

void ScoreSystem::resetCurrentScore() noexcept {
    m_currentScore = 0;
}

void ScoreSystem::submitCurrentScore() {
    if (m_currentScore <= 0) return;

    m_topScores.push_back(m_currentScore);
    std::sort(m_topScores.begin(), m_topScores.end(), std::greater<int>());

    // Chỉ giữ Top 10
    if (m_topScores.size() > 10) {
        m_topScores.resize(10);
    }

    saveScores();
}

void ScoreSystem::loadScores() {
    m_topScores.clear();
    std::ifstream inFile(m_filePath);
    if (inFile.is_open()) {
        int val = 0;
        while (inFile >> val) {
            m_topScores.push_back(val);
        }
    }

    // Nếu rỗng và là normal, đọc file cũ assets/highscores.txt nếu có
    if (m_topScores.empty() && m_difficultyId == "normal") {
        std::ifstream oldFile("assets/highscores.txt");
        int val = 0;
        if (oldFile.is_open() && (oldFile >> val)) {
            m_topScores.push_back(val);
        }
    }

    std::sort(m_topScores.begin(), m_topScores.end(), std::greater<int>());
    if (m_topScores.size() > 10) {
        m_topScores.resize(10);
    }
}

void ScoreSystem::saveScores() const {
    std::ofstream outFile(m_filePath, std::ios::trunc);
    if (outFile.is_open()) {
        for (int sc : m_topScores) {
            outFile << sc << "\n";
        }
    } else {
        std::cerr << "[ScoreSystem WARNING] Could not save scores to " << m_filePath << std::endl;
    }
}

std::vector<int> ScoreSystem::getTop10ForDifficulty(const std::string& difficultyId) {
    std::string path = getFilePathForDifficulty(difficultyId);
    std::vector<int> list;
    std::ifstream inFile(path);
    if (inFile.is_open()) {
        int val = 0;
        while (inFile >> val) {
            list.push_back(val);
        }
    } else if (difficultyId == "normal") {
        std::ifstream oldFile("assets/highscores.txt");
        int val = 0;
        if (oldFile.is_open() && (oldFile >> val)) {
            list.push_back(val);
        }
    }

    std::sort(list.begin(), list.end(), std::greater<int>());
    if (list.size() > 10) {
        list.resize(10);
    }
    return list;
}

} // namespace systems
