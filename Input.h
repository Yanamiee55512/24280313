#pragma once
#include <atomic>

class Input {
public:
    Input();
    void start();
    void stop();
    bool hasInput();
    char getInput();
private:
    std::atomic<bool> running;
    char lastInput;
};
