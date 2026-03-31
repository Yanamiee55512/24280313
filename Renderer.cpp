#include "Renderer.h"
#include <iostream>
#include <windows.h>

Renderer::Renderer(int width, int height) : width(width), height(height), useBuffer1(true) {
    buffer1.resize(height, std::vector<char>(width, ' '));
    buffer2.resize(height, std::vector<char>(width, ' '));
}

void Renderer::clear() {
    auto& buf = useBuffer1 ? buffer1 : buffer2;
    for (auto& row : buf) {
        std::fill(row.begin(), row.end(), ' ');
    }
}

void Renderer::drawChar(int x, int y, char c) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        auto& buf = useBuffer1 ? buffer1 : buffer2;
        buf[y][x] = c;
    }
}

void Renderer::drawString(int x, int y, const std::string& str) {
    for (size_t i = 0; i < str.size(); ++i) {
        drawChar(x + i, y, str[i]);
    }
}

void Renderer::render() {
    swapBuffers();
    auto& buf = useBuffer1 ? buffer2 : buffer1;
    COORD coord = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    for (const auto& row : buf) {
        for (char c : row) std::cout << c;
        std::cout << '\n';
    }
}

void Renderer::swapBuffers() {
    useBuffer1 = !useBuffer1;
}
