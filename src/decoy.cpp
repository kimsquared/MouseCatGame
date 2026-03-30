#include "decoy.h"
#include "mouse.h"
#include <random>

Decoy::Decoy(int row, int col, Maze& maze, Mouse* mouse, Cat* cat) :
    Entity("Decoy", row, col),
    maze_(maze),
    mouse_(mouse),
    cat_(cat),
    lifetime_(0),
    justActivated_(false)
    {}

// If the decoy was just activated, we stay in place for that turn
// If not, then we just move towards a random walkable cell that is not the mouse or the cat (and it's adjacent cells)
// Decrement lifetime if still active
void Decoy::update() {
    if (justActivated_) {
        justActivated_ = false;
        return;
    }

    std::pair<int, int> viableStep = findViablePath(mouse_->getLocation(), cat_->getLocation());
    setPosition(viableStep.first, viableStep.second);

    if (lifetime_ > 0) {
        lifetime_--;
    }
}

// Sets the decoy's just activated flag, it's lifetime and places it on the the maze's (row, col) cell
void Decoy::activate(int row, int col) {
    justActivated_ = true;
    lifetime_ = MAX_LIFETIME;
    setPosition(row, col);
}

void Decoy::deactivate() {
    lifetime_ = 0;
}

// Selects a random viable path from the walkable cells near the decoy that are not occupied by the mouse or cat (and it's walkable neighbors)
std::pair<int,int> Decoy::findViablePath(std::pair<int,int> mousePos, std::pair<int,int> catPos) {
    std::vector<std::pair<int,int>> neighbors = maze_.getNeighborWalkCells(location_);
    std::vector<std::pair<int,int>> invalidCells = maze_.getNeighborWalkCells(catPos);
    invalidCells.push_back(mousePos);
    invalidCells.push_back(catPos);

    neighbors.erase(
        std::remove_if(neighbors.begin(), neighbors.end(), [&](std::pair<int,int> cell) {
            return std::find(invalidCells.begin(), invalidCells.end(), cell) != invalidCells.end();
        }),
        neighbors.end()
    );

    if (neighbors.empty()) return location_;

    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> d(0, neighbors.size() - 1);
    int roll = d(rng);

    return neighbors.at(roll);
}

bool Decoy::isActive() const {
    return lifetime_ > 0;
}