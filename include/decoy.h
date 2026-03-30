#pragma once
#include "entity.h"
#include "maze.h"
#include "cat.h"

class Mouse;

class Decoy : public Entity {
    Maze& maze_;
    Mouse* mouse_;
    Cat* cat_;
    int lifetime_;
    bool justActivated_;

    static constexpr int MAX_LIFETIME = 6;

    public:
        // Base Methods: Constructor
        Decoy(int row, int col, Maze& maze, Mouse* mouse, Cat* cat);

        // Methods
        void update() override;
        void activate(int row, int col);
        void deactivate();
        std::pair<int,int> findViablePath(std::pair<int,int> mousePos, std::pair<int,int> catPos);
        bool isActive() const;
};