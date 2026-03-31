#pragma once
#include "Snake.h"
#include "Food.h"
#include "Renderer.h"
#include "Input.h"
#include "SaveSystem.h"
#include <memory>

enum class GameState {
    MENU,
    RUNNING,
    PAUSED,
    GAMEOVER
};

class Game {
public:
    Game(int width, int height);
    void run();
    void saveGame(const std::string& filename);
    bool loadGame(const std::string& filename);
private:
    void processInput();
    void update();
    void render();
    void reset();
    void showMenu();
    void showGameOver();
    int width, height;
    int score;
    GameState state;
    Snake snake;
    Food food;
    Renderer renderer;
    Input input;
    SaveSystem saveSystem;
    std::string lastSaveFile;
};
