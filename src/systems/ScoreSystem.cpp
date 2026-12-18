#include "systems/ScoreSystem.h"
#include <fstream>
#include <iostream>
#include <algorithm>

namespace systems {

// tạo đường dẫn tệp lưu điểm cao theo mã độ khó
std::string ScoreSystem::getFilePathForDifficulty(const std::string& diffId) {
    return "assets/highscores_" + diffId + ".txt";
}

ScoreSystem::ScoreSystem(const std::string& difficultyId)
    : m_difficultyId(difficultyId),
      m_filePath(getFilePathForDifficulty(difficultyId)) {
    loadScores();
}

// chuyển độ khó đang theo dõi và nạp lại bảng điểm tương ứng
void ScoreSystem::setDifficulty(const std::string& difficultyId) {
    m_difficultyId = difficultyId;
    m_filePath = getFilePathForDifficulty(difficultyId);
    m_currentScore = 0;
    loadScores();
}

// cộng thêm điểm vào điểm số hiện tại của ván chơi
void ScoreSystem::addScore(int points) {
    if (points > 0) {
        m_currentScore += points;
    }
}

// lấy điểm số hiện tại của ván chơi
int ScoreSystem::getCurrentScore() const noexcept {
    return m_currentScore;
}

// lấy điểm cao nhất giữa kỷ lục cũ và điểm hiện tại
int ScoreSystem::getHighScore() const noexcept {
    if (!m_topScores.empty()) {
        return std::max(m_topScores.front(), m_currentScore);
    }
    return m_currentScore;
}

// đặt lại điểm số ván hiện tại về không
void ScoreSystem::resetCurrentScore() noexcept {
    m_currentScore = 0;
}

// ghi nhận điểm ván hiện tại vào danh sách mười điểm cao nhất rồi lưu tệp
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

// đọc danh sách điểm cao từ tệp của độ khó hiện tại
void ScoreSystem::loadScores() {
    m_topScores = getTop10ForDifficulty(m_difficultyId);
}

// ghi danh sách mười điểm cao nhất xuống tệp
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

// đọc và sắp xếp giảm dần mười điểm cao nhất của một độ khó
std::vector<int> ScoreSystem::getTop10ForDifficulty(const std::string& difficultyId) {
    std::string path = getFilePathForDifficulty(difficultyId);
    std::vector<int> list;
    std::ifstream inFile(path);
    if (inFile.is_open()) {
        int val = 0;
        while (inFile >> val) {
            list.push_back(val);
        }
    }

    std::sort(list.begin(), list.end(), std::greater<int>());
    if (list.size() > 10) {
        list.resize(10);
    }
    return list;
}

// lấy mã độ khó đang theo dõi
const std::string& ScoreSystem::getDifficulty() const noexcept {
    return m_difficultyId;
}

// lấy danh sách mười điểm cao nhất
const std::vector<int>& ScoreSystem::getTop10Scores() const {
    return m_topScores;
}

} // namespace systems
