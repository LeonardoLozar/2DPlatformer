#include "pch.h"
#include <SDL3/SDL.h>
#include <iostream>
#include "Game.h"
#include "Snake.cpp"

int main() {
    int option = 0;

    std::cout << "================================\n";
    std::cout << "       Mini Games menu          \n";
    std::cout << "================================\n";
    std::cout << "1- Pong \n";
    std::cout << "2- Platformer 2D \n";
    std::cout << "3- Shooter \n";
    std::cout << "4-  \n";
    std::cout << "0- Exit \n";
    std::cout << "Enter an option \n";
    std::cin >> option;

    if (option == 0) {
        std::cout << "Exiting the program. Goodbye!\n";
        return 0;
    } else if (option == 1) {
        std::cout << "Pong game selected. (Not implemented yet)\n";
        return 0;
    } else if (option == 2) {
        std::cout << "Starting Platformer 2D...\n";
        Game game;
        game.run();
    } else if (option == 3) {
        std::cout << "Shooter game selected. (Not implemented yet)\n";
        return 0;
    } else if (option == 4) {
        std::cout << "Game option 5 selected. (Not implemented yet)\n";
        return 0;
    }
    
    return 0;
}