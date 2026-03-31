#pragma once
#include <string>
#include <deque>
#include <utility>

class SaveSystem {
public:
    bool save(const std::string& filename, const std::deque<std::pair<int, int>>& snakeBody, int direction, int foodX, int foodY, int score);
    bool load(const std::string& filename, std::deque<std::pair<int, int>>& snakeBody, int& direction, int& foodX, int& foodY, int& score);
};
