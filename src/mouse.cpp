#include "mouse.h"
#include <queue>
#include <map>
#include <set>
#include <random>

Mouse::Mouse(int row, int col, Maze& maze, Decoy* decoy, Cat* cat) :
    Entity("mouse", row, col),
    maze_(maze),
    decoy_(decoy),
    cat_(cat),
    lives_(MAX_LIVES),
    decoyCD_(0)
    {}

// Moves the mouse, checks for food in that cell, deploys decoy if in "danger", reduce decoyCD timer
void Mouse::update() {

    // Move to the next location
    std::pair<int,int> next = findSafeFoodPath(location_, cat_->getLocation());
    setPosition(next.first, next.second);

    // If food in cell, eat it
    if (maze_.hasFood(row_, col_)) {
        maze_.eatFood(row_, col_);
    }

    int catDist = maze_.shortestPath(getLocation(), cat_->getLocation()).size();
    if (catDist <= 5 && decoyCD_ == 0) {
        deployDecoy();
    }

    // Reduce decoy CD timer;
    if (decoyCD_ > 0) decoyCD_--;

}

void Mouse::setDecoy(Decoy* decoy) {
    decoy_ = decoy;
}

void Mouse::deployDecoy() {

    // Select random neighbor
    auto neighbors = maze_.getNeighborWalkCells(location_);
    neighbors.erase(
        std::remove_if(neighbors.begin(), neighbors.end(), [&](std::pair<int,int> cell) {
            return cell == cat_->getLocation();
        }),
        neighbors.end()
    );

    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> d(0, neighbors.size() - 1);
    int roll = d(rng);
    std::pair<int,int> chosenNeighbor = neighbors.at(roll);

    // Activate the decoy
    decoy_->activate(chosenNeighbor.first, chosenNeighbor.second);
    decoyCD_ = MAX_DECOY_CD;
}

// Uses BFS to find the next step of path to closest food while avoiding the current catPosition and it's adjacent walkable locations
std::pair<int,int> Mouse::findSafeFoodPath(std::pair<int,int> start, std::pair<int,int> catPos) {
    std::queue<std::pair<int,int>> queue;
    std::set<std::pair<int,int>> visited;
    std::map<std::pair<int,int>, std::pair<int,int>> parent;

    queue.push(start);
    visited.insert(start);

    std::pair<int,int> foodCell = start;

    auto dangerousCells = maze_.getNeighborWalkCells(catPos);
    dangerousCells.push_back({catPos.first, catPos.second});

    while (!queue.empty()) {
        auto current = queue.front();
        queue.pop();

        if (maze_.hasFood(current.first, current.second)) {
            foodCell = current;
            break;
        }

        for (auto neighbor : maze_.getNeighborWalkCells(current)) {
            if (!visited.count(neighbor) 
                && neighbor != catPos 
                && std::find(dangerousCells.begin(), dangerousCells.end(), neighbor) == dangerousCells.end()
                ) 
            {
                visited.insert(neighbor);
                parent[neighbor] = current;
                queue.push(neighbor);
            }
        }
    }

    std::vector<std::pair<int,int>> path;
    std::pair<int,int> step = foodCell;
    while (step != start) {
        path.insert(path.begin(), step);
        step = parent[step];
    }

    if (path.empty()) return start;
    return path[0];
}

void Mouse::loseLife() {
    lives_ --;
}

int Mouse::getRemainingLives() const {
    return lives_;
}