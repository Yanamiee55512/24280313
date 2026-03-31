#include "SaveSystem.h"
#include <fstream>
#include <sstream>

bool SaveSystem::save(const std::string& filename, const std::deque<std::pair<int, int>>& snakeBody, int direction, int foodX, int foodY, int score) {
    std::ofstream ofs(filename);
    if (!ofs) return false;
    ofs << direction << ' ' << foodX << ' ' << foodY << ' ' << score << '\n';
    ofs << snakeBody.size() << '\n';
    for (const auto& p : snakeBody) {
        ofs << p.first << ' ' << p.second << '\n';
    }
    return true;
}

bool SaveSystem::load(const std::string& filename, std::deque<std::pair<int, int>>& snakeBody, int& direction, int& foodX, int& foodY, int& score) {
    std::ifstream ifs(filename);
    if (!ifs) return false;
    snakeBody.clear();
    ifs >> direction >> foodX >> foodY >> score;
    size_t len;
    ifs >> len;
    for (size_t i = 0; i < len; ++i) {
        int x, y;
        ifs >> x >> y;
        snakeBody.push_back({x, y});
    }
    return true;
}
