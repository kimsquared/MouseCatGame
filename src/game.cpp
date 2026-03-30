#include "game.h"
#include <random>
#include <thread>
#include <chrono>


Game::Game(int width, int height, unsigned int seed) : maze_(width, height), running_(true)
{
    maze_.generateMaze(seed);
    cat_ = std::make_unique<Cat>(maze_.getHeight() - 2, maze_.getWidth() - 2, maze_, nullptr);
    mouse_ = std::make_unique<Mouse>(1, 1, maze_, nullptr, cat_.get());
    decoy_ = std::make_unique<Decoy>(1, 1, maze_, mouse_.get(), cat_.get());
    cat_->setTarget(mouse_.get());
    mouse_->setDecoy(decoy_.get());
}

// Main loop for the game (one iteration of while -> one frame of the game)
// Turn order: Mouse --> Decoy --> Cat
void Game::run() {
    while (running_) {

        // mouse's Turn
        mouse_->update();
        handleDecoyTargetting();

        // Decoy's turn
        if (decoy_->isActive()) {
            decoy_->update();
        }

        // Cat's Turn
        cat_->update();

        handleCollisions();
        renderASCII();
        checkWinLose();

        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }
}

// Assigns cat's target depending on whether the decoy is currently active or not
void Game::handleDecoyTargetting() {
    if (decoy_->isActive()) {
        cat_->setTarget(decoy_.get());
    }
    else {
        cat_->setTarget(mouse_.get());
    }
}

// Checks whether the cat is in the same location as either the Cat or the Decoy
// If Cat: destroys mouse and resets the positions for all entities in the game to the beginning states
// If Decoy: deactivates it
void Game::handleCollisions() {
    if (mouse_->getLocation() == cat_->getLocation()) {
        mouse_->loseLife();
        std::cout << "Lost a life!\n";
        resetPositions();
    } else if (decoy_->getLocation() == cat_->getLocation()) {
        if (decoy_->isActive()) {
            decoy_->deactivate();
            std::cout << "Decoy Destroyed!\n\n";
        }
    }
}

// Resets the position of the mouse and cat to the beginning state of the game and deactivates the decoy
void Game::resetPositions() {
    mouse_ -> setPosition(1, 1);
    decoy_ -> deactivate();
    cat_ -> setPosition(maze_.getHeight() - 2, maze_.getWidth() - 2);
}


// A way to visually see the game state per frame in the terminal (mainly used for testing)
void Game::renderASCII() {
    for (int i = 0; i < maze_.getHeight(); i++) {
        for (int j = 0; j < maze_.getWidth(); j++) {
            if (mouse_->getRow() == i && mouse_->getCol() == j && decoy_->isActive() && decoy_->getRow() == i && decoy_->getCol() == j) {
                std::cout << " T ";
            }
            else if (mouse_->getRow() == i && mouse_->getCol() == j) {
                std::cout << " M ";
            }
            else if (cat_->getRow() == i && cat_->getCol() == j) {
                std::cout << " C ";
            }
            else if (decoy_->isActive() && decoy_->getRow() == i && decoy_->getCol() == j) {
                std::cout << " D ";
            }
            else if (maze_.isWall(i, j)) {
                std::cout << " # ";
            }
            else if (maze_.hasFood(i, j)) {
                std::cout << " . ";
            }
            else {
                std::cout << "   ";
            }
        }
        std::cout << '\n';
    }
    std::cout << '\n';
    std::cout << "Lives: " << mouse_->getRemainingLives() << "\n";
    std::cout << "---------------------------------\n\n";
}


// Checks game end condition:
// Win: Collect all of the pellets in 3 lives
// Lose: Lose all 3 lives
void Game::checkWinLose() {
    if (mouse_->getRemainingLives() == 0) {
        std::cout << "The mouse lost before getting all of the cheese!\n";
        running_ = false;
    } else if (!maze_.foodRemaining()) {
        std::cout << "We won GG!\n";
        running_ = false;
    }
}