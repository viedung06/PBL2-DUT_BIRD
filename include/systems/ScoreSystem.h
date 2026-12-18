#ifndef SCORE_SYSTEM_HPP
#define SCORE_SYSTEM_HPP

#include <string>
#include <vector>

namespace systems {

/**
 * @brief Hệ thống quản lý điểm số và lưu trữ bảng xếp hạng Top 10 theo từng cấp độ khó.
 */
class ScoreSystem {
public:
    explicit ScoreSystem(const std::string& difficultyId = "normal");
    ~ScoreSystem() = default;

    void setDifficulty(const std::string& difficultyId);
    const std::string& getDifficulty() const noexcept;

    void addScore(int points = 1);
    int getCurrentScore() const noexcept;
    int getHighScore() const noexcept;
    void resetCurrentScore() noexcept;

    // Bảng xếp hạng Top 10
    const std::vector<int>& getTop10Scores() const;
    void submitCurrentScore(); // Đưa điểm hiện tại vào Top 10 và lưu file

    void loadScores();
    void saveScores() const;

    static std::vector<int> getTop10ForDifficulty(const std::string& difficultyId);

private:
    static std::string getFilePathForDifficulty(const std::string& diffId);

    int m_currentScore{0};
    std::string m_difficultyId{"normal"};
    std::string m_filePath;
    std::vector<int> m_topScores; // Tối đa 10 phần tử, sắp xếp giảm dần
};

} // namespace systems

#endif // SCORE_SYSTEM_HPP
