
#pragma once
#include <utility>
#include <deque>

class Food {
public:
    Food(int width, int height);
    void respawn(const std::deque<std::pair<int, int>>& snakeBody);
    std::pair<int, int> getPosition() const;
    void setPosition(int x, int y);
private:
    int x, y;
    int width, height;
};
