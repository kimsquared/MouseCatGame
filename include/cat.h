#pragma once
#include "entity.h"
#include "maze.h"

class Cat : public Entity {
    Maze& maze_;
    Entity* target_;

    public:
        // Base Methods: Constructor
        Cat(int row, int col, Maze& maze, Entity* target);
        
        // Methods
        void update() override;
        void setTarget(Entity* target);
};