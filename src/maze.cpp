#include "maze.h"
#include <random>
#include <stack>
#include <set>
#include <queue>
#include <map>
#include <algorithm>

Maze::Maze(int width, int height) : 
    gridWidth(width), 
    gridHeight(height), 
    grid(height, std::vector<TileType>(width, TileType::Wall)), 
    foodCount(0) {}

// Generates a seeded maze using recursive backtracking DFS search. "Randomly" places floors through seeded random loop generation
void Maze::generateMaze(unsigned int seed) {

    // Seed
    std::mt19937 rng(seed);
    
    // DFS maze generation with backtracking
    std::stack<std::pair<int,int>> backtrack;
    setTile(1, 1, TileType::Food);
    foodCount++;
    backtrack.push({1, 1});

    while (!backtrack.empty()) {
        std::pair<int, int> currentCell = backtrack.top();

        std::vector<std::pair<int,int>> neighbors = getUnvisitedNeighbors(currentCell);

        if (neighbors.empty()) {
            backtrack.pop();
        }
        else {
            std::uniform_int_distribution<int> d(0, neighbors.size() - 1);
            int roll = d(rng);
            std::pair<int,int> chosenNeighbor = neighbors.at(roll);
            setTile(chosenNeighbor.first, chosenNeighbor.second, TileType::Food);
            setTile((chosenNeighbor.first + currentCell.first) / 2, (chosenNeighbor.second + currentCell.second) / 2, TileType::Food);
            foodCount += 2;
            backtrack.push(chosenNeighbor);
        }
    }

    // Seeded random loop generation
    std::uniform_real_distribution<float> chance(0.0f, 1.0f);

    for (int row = 1; row < gridHeight - 1; row++) {
        for (int col = 1; col < gridWidth - 1; col++) {
            if (!isWall(row, col)) continue;

            // Note: Only consider one even, one odd
            // Odd, Odd: walkable cell (exluding borders)
            // Even, Even: can result in corners (e.g (4,4))
            
            //    0  1  2  3  4  5  6
            // 0  #  #  #  #  #  #  #
            // 1  #     #           #
            // 2  #     #     #     #
            // 3  #           #     #
            // 4  #  #  #  #  #     #
            // 5  #                 #
            // 6  #  #  #  #  #  #  #

            bool isOddEven = (row % 2 == 0) != (col % 2 == 0);
            if (!isOddEven) continue;

            if (chance(rng) < 0.4f) {
                setTile(row, col, TileType::Food);
                foodCount++;
            }
        }
    }
}


// Helper function for getting unvisited neighbors for DFS maze generation
std::vector<std::pair<int,int>> Maze::getUnvisitedNeighbors(std::pair<int,int> cell) {
    std::vector<std::pair<int,int>> neighbors;
    std::pair<int,int> neighbor;

    // Cell Above
    if (isInBounds(cell.first, cell.second - 2) && isWall(cell.first, cell.second - 2)) {
        neighbor = {cell.first, cell.second - 2};
        neighbors.push_back(neighbor);
    }

    // Cell Right
    if (isInBounds(cell.first + 2, cell.second) && isWall(cell.first + 2, cell.second)) {
        neighbor = {cell.first + 2, cell.second};
        neighbors.push_back(neighbor);
    }

    // Cell Below
    if (isInBounds(cell.first, cell.second + 2) && isWall(cell.first, cell.second + 2)) {
        neighbor = {cell.first, cell.second + 2};
        neighbors.push_back(neighbor);
    }

    // Cell Left
    if (isInBounds(cell.first - 2, cell.second) && isWall(cell.first - 2, cell.second)) {
        neighbor = {cell.first - 2, cell.second};
        neighbors.push_back(neighbor);
    }

    return neighbors;
}

// Checks whether the given (row, col) cell is within bounds of the maze
bool Maze::isInBounds(int row, int col) {
    return (row >= 0 && col >= 0 && row < gridHeight && col < gridWidth);
}

// Gets all walkable cells adjacent to the (row, col) cell
std::vector<std::pair<int,int>> Maze::getNeighborWalkCells(std::pair<int,int> cell) {
    std::vector<std::pair<int,int>> neighbors;
    std::pair<int,int> neighbor;

    // Cell Above
    if (isInBounds(cell.first, cell.second - 1) && isWalkable(cell.first, cell.second - 1)) {
        neighbor = {cell.first, cell.second - 1};
        neighbors.push_back(neighbor);
    }

    // Cell Right
    if (isInBounds(cell.first + 1, cell.second) && isWalkable(cell.first + 1, cell.second)) {
        neighbor = {cell.first + 1, cell.second};
        neighbors.push_back(neighbor);
    }

    // Cell Below
    if (isInBounds(cell.first, cell.second + 1) && isWalkable(cell.first, cell.second + 1)) {
        neighbor = {cell.first, cell.second + 1};
        neighbors.push_back(neighbor);
    }

    // Cell Left
    if (isInBounds(cell.first - 1, cell.second) && isWalkable(cell.first - 1, cell.second)) {
        neighbor = {cell.first - 1, cell.second};
        neighbors.push_back(neighbor);
    }

    return neighbors;
}

// Find the shortest path between start and end cells using BFS
std::vector<std::pair<int,int>> Maze::shortestPath(std::pair<int,int> start, std::pair<int, int> end) {
    std::queue<std::pair<int, int>> queue;
    std::set<std::pair<int, int>> visited;
    std::map<std::pair<int, int>, std::pair<int, int>> parent;

    queue.push({start.first, start.second});
    visited.insert({start.first, start.second});

    while (!queue.empty()) {
        std::pair<int,int> currentCell = queue.front();
        queue.pop();

        if (currentCell == end) {
            break;
        }

        std::vector<std::pair<int, int>> neighbors = getNeighborWalkCells(currentCell);
        
        for (auto neighbor : neighbors) {
            if (!visited.count(neighbor)) {
                visited.insert(neighbor);
                parent.insert({neighbor, currentCell});
                queue.push(neighbor);
            }
        }
    }

    std::vector<std::pair<int, int>> path;
    std::pair<int, int> step = end;
    while (step != start) {
        path.insert(path.begin(), step);
        step = parent[step];
    }

    if (path.empty()) return {};
    else return path;
}

TileType Maze::getTileType(int row, int col) const {
    return grid.at(row).at(col);
}

void Maze::setTile(int row, int col, TileType type) {
    grid.at(row).at(col) = type;
}

bool Maze::isWall(int row, int col) const {
    return grid.at(row).at(col) == TileType::Wall;
}

bool Maze::isWalkable(int row, int col) const {
    return (grid.at(row).at(col) == TileType::Floor || grid.at(row).at(col) == TileType::Food);
}

bool Maze::hasFood(int row, int col) const {
    return grid.at(row).at(col) == TileType::Food;
}

void Maze::eatFood(int row, int col) {
    grid.at(row).at(col) = TileType::Floor;
    foodCount--;
}

int Maze::foodRemaining() const {
    return foodCount;
}

int Maze::getWidth() const {
    return gridWidth;
}

int Maze::getHeight() const {
    return gridHeight;
}