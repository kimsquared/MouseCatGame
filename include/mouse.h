#pragma once
#include "entity.h"
#include "maze.h"
#include "decoy.h"
#include "cat.h"

class Mouse : public Entity {
    Maze& maze_;
    Decoy* decoy_;
    Cat* cat_;
    int lives_;
    int decoyCD_;

    static constexpr int MAX_LIVES = 3;
    static constexpr int MAX_DECOY_CD = 10;

    public:
        // Base Methods: Constructor
        Mouse(int row, int col, Maze& maze, Decoy* decoy, Cat* cat);

        // Methods
        void update() override;
        void setDecoy(Decoy* decoy);
        void deployDecoy();
        std::pair<int,int> findSafeFoodPath(std::pair<int,int> start, std::pair<int,int> catPos);
        void loseLife();

        // Getters
        int getRemainingLives() const;
};