#pragma once
#include <vector>
#include <utility>

// Enumerable for the different states of a tile in a maze
enum class TileType {
    Wall,
    Floor,
    Food
};

// Maze class for creation and getting information about the generated maze
class Maze {
    std::vector<std::vector<TileType>> grid;
    int gridWidth;
    int gridHeight;
    int foodCount;

    public:
        // Base Methods: Constructor
        Maze(int width, int height);

        // Methods
        void generateMaze(unsigned int seed);
        std::vector<std::pair<int,int>> getUnvisitedNeighbors(std::pair<int,int> cell);
        std::vector<std::pair<int,int>> getNeighborWalkCells(std::pair<int,int> cell);
        bool isInBounds(int row, int col);
        TileType getTileType(int row, int col) const;
        std::vector<std::pair<int,int>> shortestPath(std::pair<int,int> start, std::pair<int, int> end);
        void setTile(int row, int col, TileType type);
        bool isWall(int row, int col) const;
        bool isWalkable(int row, int col) const;
        bool hasFood(int row, int col) const;
        void eatFood(int row, int col);
        int foodRemaining() const;

        // Getters
        int getWidth() const;
        int getHeight() const;
};