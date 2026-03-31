#pragma once
#include <vector>
#include <string>

class Renderer {
public:
    Renderer(int width, int height);
    void clear();
    void drawChar(int x, int y, char c);
    void render();
    void drawString(int x, int y, const std::string& str);
private:
    int width, height;
    std::vector<std::vector<char>> buffer1;
    std::vector<std::vector<char>> buffer2;
    bool useBuffer1;
    void swapBuffers();
};
