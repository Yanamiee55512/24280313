#include "Game.h"
#include <chrono>
#include <thread>
#include <iostream>

Game::Game(int width, int height)
    : width(width), height(height), score(0),
      state(GameState::MENU),
      snake(width / 2, height / 2),
      food(width, height),
      renderer(width, height) {}

void Game::run() {
    input.start();
    while (true) {
        switch (state) {
        case GameState::MENU:
            showMenu();
            break;
        case GameState::RUNNING:
            processInput();
            update();
            render();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            break;
        case GameState::PAUSED:
            render();
            processInput();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            break;
        case GameState::GAMEOVER:
            showGameOver();
            break;
        }
    }
    input.stop();
}

void Game::processInput() {
    if (input.hasInput()) {
        char c = input.getInput();
        switch (c) {
        case 'w': case 'W': snake.setDirection(Direction::UP); break;
        case 's': case 'S': snake.setDirection(Direction::DOWN); break;
        case 'a': case 'A': snake.setDirection(Direction::LEFT); break;
        case 'd': case 'D': snake.setDirection(Direction::RIGHT); break;
        case 'p': case 'P':
            if (state == GameState::RUNNING) state = GameState::PAUSED;
            else if (state == GameState::PAUSED) state = GameState::RUNNING;
            break;
        case 'q': case 'Q':
            std::cout << "\nQuit Game\n";
            exit(0);
        case 'r': case 'R':
            if (state == GameState::GAMEOVER) {
                reset();
                state = GameState::RUNNING;
            }
            break;
        case 'l': case 'L':
            if (state == GameState::MENU || state == GameState::GAMEOVER) {
                if (loadGame("save.txt")) {
                    state = GameState::RUNNING;
                } else {
                    std::cout << "\nLoad failed\n";
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                }
            }
            break;
        case 'k': case 'K':
            if (state == GameState::RUNNING || state == GameState::PAUSED) {
                saveGame("save.txt");
            }
            break;
        }
    }
}

void Game::update() {
    snake.move();
    if (snake.checkCollision(width, height) || snake.checkSelfCollision()) {
        state = GameState::GAMEOVER;
        return;
    }
    auto head = snake.getHead();
    auto foodPos = food.getPosition();
    if (head == foodPos) {
        snake.grow();
        score += 10;
        food.respawn(snake.getBody());
    }
}

void Game::render() {
    renderer.clear();
    // 画边框
    for (int x = 0; x < width; ++x) {
        renderer.drawChar(x, 0, '#');
        renderer.drawChar(x, height - 1, '#');
    }
    for (int y = 0; y < height; ++y) {
        renderer.drawChar(0, y, '#');
        renderer.drawChar(width - 1, y, '#');
    }
    // 画蛇
    bool first = true;
    for (const auto& p : snake.getBody()) {
        renderer.drawChar(p.first, p.second, first ? 'O' : 'o');
        first = false;
    }
    // 画食物
    auto foodPos = food.getPosition();
    renderer.drawChar(foodPos.first, foodPos.second, '*');
    // 分数
    renderer.drawString(2, height, "Score: " + std::to_string(score));
    if (state == GameState::PAUSED) {
        renderer.drawString(width / 2 - 4, height / 2, "[PAUSED]");
    }
    renderer.render();
}

void Game::reset() {
    snake.reset(width / 2, height / 2);
    food.respawn(snake.getBody());
    score = 0;
}

void Game::showMenu() {
    system("cls");
    std::cout << "====================\n";
    std::cout << "   SNAKE GAME   \n";
    std::cout << "====================\n";
    std::cout << "WASD: Move\n";
    std::cout << "P: Pause/Resume    Q: Quit\n";
    std::cout << "K: Save            L: Load\n";
    std::cout << "Press any key to start...\n";
    while (!input.hasInput()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    input.getInput();
    reset();
    state = GameState::RUNNING;
}

void Game::showGameOver() {
    system("cls");
    std::cout << "===== GAME OVER =====\n";
    std::cout << "Score: " << score << "\n";
    std::cout << "R: Restart    L: Load    Q: Quit\n";
    while (state == GameState::GAMEOVER) {
        processInput();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void Game::saveGame(const std::string& filename) {
    auto& body = snake.getBody();
    auto foodPos = food.getPosition();
    saveSystem.save(filename, body, (int)snake.getDirection(), foodPos.first, foodPos.second, score);
}

bool Game::loadGame(const std::string& filename) {
    std::deque<std::pair<int, int>> body;
    int dir, fx, fy, sc;
    if (!saveSystem.load(filename, body, dir, fx, fy, sc)) return false;
    snake.reset(width / 2, height / 2);
    for (size_t i = 0; i < body.size(); ++i) {
        if (i == 0) continue;
        snake.grow();
        snake.move();
    }
    food.setPosition(fx, fy);
    score = sc;
    snake.setDirection((Direction)dir);
    return true;
}
