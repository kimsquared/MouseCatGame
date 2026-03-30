#pragma once
#include <iostream>
#include <memory>
#include "maze.h"
#include "mouse.h"
#include "decoy.h"
#include "cat.h"

// Overseer class for the operations of the game.
class Game {
    Maze maze_;
    std::unique_ptr<Mouse> mouse_;
    std::unique_ptr<Decoy> decoy_;
    std::unique_ptr<Cat> cat_;
    bool running_;

    public:
        // Base Methods: Constructor
        Game(int width, int height, unsigned int seed);

        // Methods
        void run();
        void handleCollisions();
        void resetPositions();
        void handleDecoyTargetting();
        void renderASCII();
        void checkWinLose();
};