#include "entity.h"

Entity::Entity(std::string name, int row, int col) : 
    name_(name), 
    location_({row, col}),
    row_(row),
    col_(col)
    {}

void Entity::setPosition(int row, int col) {
    row_ = row;
    col_ = col;
    location_ = {row, col};
}

std::string Entity::getName() const {
    return name_;
}

std::pair<int, int> Entity::getLocation() const {
    return location_;
}

int Entity::getRow() const {
    return row_;
}

int Entity::getCol() const {
    return col_;
}