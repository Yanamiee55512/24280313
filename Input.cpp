#include "Input.h"
#include <conio.h>
#include <thread>

Input::Input() : running(false), lastInput(0) {}

void Input::start() {
    running = true;
    std::thread([this]() {
        while (running) {
            if (_kbhit()) {
                lastInput = _getch();
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }).detach();
}

void Input::stop() {
    running = false;
}

bool Input::hasInput() {
    return lastInput != 0;
}

char Input::getInput() {
    char c = lastInput;
    lastInput = 0;
    return c;
}
