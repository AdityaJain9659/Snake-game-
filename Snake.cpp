#include "Snake.h"
#include <cstddef>  // For size_t

// Constructor - ENCAPSULATION: Initializes private members
// INHERITANCE: Calls parent Entity constructor
Snake::Snake(int startX, int startY) : Entity(startX, startY), direction('R'), length(1) {
    // Initialize snake with a single segment at starting position
    body.push_back(std::make_pair(startX, startY));
}

// POLYMORPHISM: Override update method from Entity base class
void Snake::update() {
    // Calculate new head position based on current direction
    std::pair<int, int> newHead = body[0];
    
    switch (direction) {
        case 'U': newHead.second--; break;  // Move up (decrease Y)
        case 'D': newHead.second++; break;  // Move down (increase Y)
        case 'L': newHead.first--; break;   // Move left (decrease X)
        case 'R': newHead.first++; break;   // Move right (increase X)
    }
    
    // Update head position (ENCAPSULATION: using setter from base class)
    setPosition(newHead.first, newHead.second);
    
    // Add new head to the front
    body.insert(body.begin(), newHead);
    
    // If snake hasn't grown, remove the tail
    // Growth is handled separately by grow() method
    if (body.size() > length) {
        body.pop_back();
    }
}

// POLYMORPHISM: Override draw method (actual drawing handled by Board class)
void Snake::draw() {
    // Drawing logic is handled by Board class for better separation of concerns
    // This method exists to satisfy the polymorphic interface
}

// ENCAPSULATION: Public method to change direction (controlled access)
void Snake::changeDirection(char newDirection) {
    // Prevent reversing into itself (e.g., can't go left if currently going right)
    if ((direction == 'U' && newDirection == 'D') ||
        (direction == 'D' && newDirection == 'U') ||
        (direction == 'L' && newDirection == 'R') ||
        (direction == 'R' && newDirection == 'L')) {
        return;  // Invalid direction change, ignore
    }
    direction = newDirection;
}

// ENCAPSULATION: Grow the snake when food is eaten
void Snake::grow() {
    length++;
    // The body will grow naturally in the next update() call
}

// ENCAPSULATION: Check collision with walls
bool Snake::checkCollision(int boardWidth, int boardHeight) const {
    if (body.empty()) return true;
    
    int headX = body[0].first;
    int headY = body[0].second;
    
    // Check if head is outside board boundaries
    return (headX < 0 || headX >= boardWidth || headY < 0 || headY >= boardHeight);
}

// ENCAPSULATION: Check if snake collides with itself
bool Snake::checkSelfCollision() const {
    if (body.size() < 2) return false;
    
    std::pair<int, int> head = body[0];
    
    // Check if head position matches any body segment (skip the head itself)
    for (size_t i = 1; i < body.size(); i++) {
        if (body[i].first == head.first && body[i].second == head.second) {
            return true;
        }
    }
    return false;
}

// Getter method - ENCAPSULATION
std::pair<int, int> Snake::getHead() const {
    if (!body.empty()) {
        return body[0];
    }
    return std::make_pair(0, 0);
}

// Check if a position is occupied by the snake - used for food placement
bool Snake::isPositionOnSnake(int checkX, int checkY) const {
    for (const auto& segment : body) {
        if (segment.first == checkX && segment.second == checkY) {
            return true;
        }
    }
    return false;
}

// Getter methods - ENCAPSULATION
char Snake::getDirection() const {
    return direction;
}

int Snake::getLength() const {
    return length;
}

const std::vector<std::pair<int, int>>& Snake::getBody() const {
    return body;
}

