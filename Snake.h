#pragma once
#include <deque>
#include <utility>

enum class Direction {
    UP, DOWN, LEFT, RIGHT
};

class Snake {
public:
    Snake(int startX, int startY);
    void reset(int startX, int startY);
    void setDirection(Direction dir);
    Direction getDirection() const;
    void move();
    void grow();
    bool checkCollision(int width, int height) const;
    bool checkSelfCollision() const;
    bool isOnPosition(int x, int y) const;
    const std::deque<std::pair<int, int>>& getBody() const;
    std::pair<int, int> getHead() const;
private:
    std::deque<std::pair<int, int>> body;
    Direction direction;
    bool growFlag;
};
