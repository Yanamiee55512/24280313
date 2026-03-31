#include "Food.h"
#include <random>
#include <deque>

Food::Food(int width, int height) : width(width), height(height) {
    x = width / 2;
    y = height / 2;
}

void Food::respawn(const std::deque<std::pair<int, int>>& snakeBody) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> disX(0, width - 1);
    std::uniform_int_distribution<> disY(0, height - 1);
    while (true) {
        int nx = disX(gen);
        int ny = disY(gen);
        bool onSnake = false;
        for (const auto& p : snakeBody) {
            if (p.first == nx && p.second == ny) {
                onSnake = true;
                break;
            }
        }
        if (!onSnake) {
            x = nx;
            y = ny;
            break;
        }
    }
}

std::pair<int, int> Food::getPosition() const {
    return {x, y};
}

void Food::setPosition(int x_, int y_) {
    x = x_;
    y = y_;
}
