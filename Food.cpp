#include "Food.h"
#include "Snake.h"
#include <cstdlib>
#include <ctime>

// Constructor - ENCAPSULATION: Initializes private members
// INHERITANCE: Calls parent Entity constructor
Food::Food(int x, int y) : Entity(x, y), consumed(false) {}

// POLYMORPHISM: Override update method from Entity base class
void Food::update() {
    // Food doesn't move on its own, but position is updated when consumed
    // This method satisfies the polymorphic interface
}

// POLYMORPHISM: Override draw method (actual drawing handled by Board class)
void Food::draw() {
    // Drawing logic is handled by Board class for better separation of concerns
}

// ENCAPSULATION: Generate a new random position that doesn't overlap with snake
void Food::generateNewPosition(int boardWidth, int boardHeight, const Snake& snake) {
    int newX, newY;
    
    // Keep generating random positions until we find one not occupied by snake
    do {
        newX = rand() % boardWidth;
        newY = rand() % boardHeight;
    } while (snake.isPositionOnSnake(newX, newY));
    
    // Update position using setter from base class (ENCAPSULATION)
    setPosition(newX, newY);
    consumed = false;
}

// Getter method - ENCAPSULATION
bool Food::isConsumed() const {
    return consumed;
}

// ENCAPSULATION: Mark food as consumed
void Food::consume() {
    consumed = true;
}

// ENCAPSULATION: Reset food state
void Food::reset() {
    consumed = false;
}

