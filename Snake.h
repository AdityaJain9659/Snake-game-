#ifndef SNAKE_H
#define SNAKE_H

#include "Entity.h"
#include <vector>
#include <utility>

// INHERITANCE: Snake inherits from Entity base class
class Snake : public Entity {
private:
    // ENCAPSULATION: Private data members - snake's internal state is hidden
    std::vector<std::pair<int, int>> body;  // Vector of (x, y) pairs representing snake body segments
    char direction;  // Current direction: 'U' (up), 'D' (down), 'L' (left), 'R' (right)
    int length;      // Current length of the snake
    
public:
    // Constructor
    Snake(int startX = 10, int startY = 10);
    
    // POLYMORPHISM: Override virtual methods from Entity base class
    void update() override;  // Update snake position based on direction
    void draw() override;    // Draw snake (handled by Board class, but interface exists)
    
    // Public methods demonstrating ENCAPSULATION
    void changeDirection(char newDirection);  // Change movement direction
    void grow();                              // Increase snake length when food is eaten
    bool checkCollision(int boardWidth, int boardHeight) const;  // Check wall collision
    bool checkSelfCollision() const;          // Check if snake collides with itself
    std::pair<int, int> getHead() const;      // Get head position
    bool isPositionOnSnake(int checkX, int checkY) const;  // Check if position is part of snake
    
    // Getter methods
    char getDirection() const;
    int getLength() const;
    const std::vector<std::pair<int, int>>& getBody() const;
};

#endif // SNAKE_H

