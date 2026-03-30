#include "cat.h"
#include <vector>

Cat::Cat(int row, int col, Maze& maze, Entity* target) : 
    Entity("cat", row, col), 
    maze_(maze),
    target_(target)
    {}

// Moves one step towards nearest target
void Cat::update() {
    std::vector<std::pair<int, int>> shortestPath = maze_.shortestPath(location_, target_->getLocation());
    
    std::pair<int, int> next;
    if (shortestPath.empty()) {
        next = location_;
    } else {
        next = shortestPath[0];
    }

    setPosition(next.first, next.second);
}

// Sets chase target for the Cat (Mouse or Decoy)
void Cat::setTarget(Entity* target) {
    target_ = target;
}