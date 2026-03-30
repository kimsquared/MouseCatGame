#include <iostream>
#include <memory>
#include "game.h"

// Initialize game
int main() {
    std::cout << "Initializing mouse-cat game simulation. GLHF!\n";

    // Seed Input
    unsigned int seedInput;
    std::cout << "Please enter the seed you'd like to play in:\n";
    std::cin >> seedInput;
    std::cout << "Loading maze with seed: " << seedInput << "\n\n";
    
    // Initialize the game
    std::unique_ptr<Game> game = std::make_unique<Game>(11, 11, seedInput);
    game->run();

    return 0;
};