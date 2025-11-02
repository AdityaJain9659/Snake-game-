#include "Entity.h"

// Constructor demonstrating ENCAPSULATION
Entity::Entity(int x, int y) : x(x), y(y) {}

// Getter methods - ENCAPSULATION: controlled access to private members
int Entity::getX() const {
    return x;
}

int Entity::getY() const {
    return y;
}

// Setter method - ENCAPSULATION: controlled modification of private members
void Entity::setPosition(int newX, int newY) {
    x = newX;
    y = newY;
}

