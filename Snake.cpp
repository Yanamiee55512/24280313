#include "Snake.h"

Snake::Snake(int startX, int startY) {
    reset(startX, startY);
}

void Snake::reset(int startX, int startY) {
    body.clear();
    body.push_back({startX, startY});
    direction = Direction::RIGHT;
    growFlag = false;
}

void Snake::setDirection(Direction dir) {
    // 防止反向
    if ((direction == Direction::UP && dir == Direction::DOWN) ||
        (direction == Direction::DOWN && dir == Direction::UP) ||
        (direction == Direction::LEFT && dir == Direction::RIGHT) ||
        (direction == Direction::RIGHT && dir == Direction::LEFT)) {
        return;
    }
    direction = dir;
}

Direction Snake::getDirection() const {
    return direction;
}

void Snake::move() {
    auto head = body.front();
    int x = head.first, y = head.second;
    switch (direction) {
        case Direction::UP:    y--; break;
        case Direction::DOWN:  y++; break;
        case Direction::LEFT:  x--; break;
        case Direction::RIGHT: x++; break;
    }
    body.push_front({x, y});
    if (!growFlag) {
        body.pop_back();
    } else {
        growFlag = false;
    }
}

void Snake::grow() {
    growFlag = true;
}

bool Snake::checkCollision(int width, int height) const {
    auto head = body.front();
    int x = head.first, y = head.second;
    return x < 0 || x >= width || y < 0 || y >= height;
}

bool Snake::checkSelfCollision() const {
    auto head = body.front();
    for (size_t i = 1; i < body.size(); ++i) {
        if (body[i] == head) return true;
    }
    return false;
}

bool Snake::isOnPosition(int x, int y) const {
    for (const auto& p : body) {
        if (p.first == x && p.second == y) return true;
    }
    return false;
}

const std::deque<std::pair<int, int>>& Snake::getBody() const {
    return body;
}

std::pair<int, int> Snake::getHead() const {
    return body.front();
}
