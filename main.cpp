#include "Game.h"
#include <windows.h>
#include <iostream>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    system("chcp 65001");
    system("cls");
    Game game(30, 20);
    game.run();
    return 0;
}
