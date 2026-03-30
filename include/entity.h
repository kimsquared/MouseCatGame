#pragma once
#include <utility>
#include <string>
#include <algorithm>

// Base class for Mouse, Decoy and Cat classes
class Entity {
    protected:
        std::string name_;
        std::pair<int, int> location_;
        int row_;
        int col_;

    public:
        // Base Methods: Constructor, Destructor
        Entity(std::string name, int row, int col);
        virtual ~Entity() = default;
        
        // Methods
        void virtual update() = 0;
        void setPosition(int row, int col);

        // Getters
        std::string getName() const;
        std::pair<int, int> getLocation() const;
        int getRow() const;
        int getCol() const;
};