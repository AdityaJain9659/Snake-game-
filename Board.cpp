#include "Board.h"
#include "Snake.h"
#include "Food.h"
#include <SFML/Graphics.hpp>
#include <sstream>

// Constructor - ENCAPSULATION: Initializes private members
Board::Board(int width, int height, int cellSize) 
    : width(width), height(height), cellSize(cellSize),
      backgroundColor(sf::Color(30, 30, 30)),      // Dark gray background
      borderColor(sf::Color(200, 200, 200)) {     // Light gray border
}

// ENCAPSULATION: Render the game using SFML
void Board::render(sf::RenderWindow& window, const Snake& snake, const Food& food, int score) {
    // Note: window.clear() is handled by Game::render() to maintain proper layering
    
    // Draw grid borders
    sf::RectangleShape border(sf::Vector2f(width * cellSize, height * cellSize));
    border.setFillColor(sf::Color::Transparent);
    border.setOutlineColor(borderColor);
    border.setOutlineThickness(2.0f);
    border.setPosition(0, 50);  // Offset for score display
    window.draw(border);
    
    // Draw grid lines for better visibility
    sf::Color gridColor(50, 50, 50);
    for (int i = 0; i <= width; i++) {
        sf::RectangleShape line(sf::Vector2f(1, height * cellSize));
        line.setFillColor(gridColor);
        line.setPosition(i * cellSize, 50);
        window.draw(line);
    }
    for (int i = 0; i <= height; i++) {
        sf::RectangleShape line(sf::Vector2f(width * cellSize, 1));
        line.setFillColor(gridColor);
        line.setPosition(0, 50 + i * cellSize);
        window.draw(line);
    }
    
    // Draw snake
    const auto& body = snake.getBody();
    for (size_t i = 0; i < body.size(); i++) {
        int x = body[i].first;
        int y = body[i].second;
        
        if (x >= 0 && x < width && y >= 0 && y < height) {
            sf::RectangleShape segment(sf::Vector2f(cellSize - 2, cellSize - 2));
            
            if (i == 0) {
                // Snake head - different color
                segment.setFillColor(sf::Color(0, 200, 0));  // Bright green
            } else {
                // Snake body - slightly darker green
                segment.setFillColor(sf::Color(0, 150, 0));
            }
            
            segment.setPosition(x * cellSize + 1, 50 + y * cellSize + 1);
            window.draw(segment);
        }
    }
    
    // Draw food (if not consumed)
    if (!food.isConsumed()) {
        int foodX = food.getX();
        int foodY = food.getY();
        if (foodX >= 0 && foodX < width && foodY >= 0 && foodY < height) {
            sf::CircleShape foodShape(cellSize / 2 - 2);
            foodShape.setFillColor(sf::Color(255, 0, 0));  // Red food
            foodShape.setPosition(foodX * cellSize + 1, 50 + foodY * cellSize + 1);
            window.draw(foodShape);
        }
    }
    
    // Draw score (using SFML text)
    // Note: In a full implementation, you'd load a font file
    // For now, we'll use a simple approach with a rectangle-based display
    sf::RectangleShape scoreBackground(sf::Vector2f(width * cellSize, 50));
    scoreBackground.setFillColor(sf::Color(20, 20, 20));
    scoreBackground.setPosition(0, 0);
    window.draw(scoreBackground);
}

// ENCAPSULATION: Render game over screen
void Board::renderGameOver(sf::RenderWindow& window, int score) {
    window.clear(sf::Color(20, 20, 40));
    
    // Draw game over background
    sf::RectangleShape overlay(sf::Vector2f(width * cellSize, height * cellSize + 50));
    overlay.setFillColor(sf::Color(0, 0, 0, 200));
    overlay.setPosition(0, 0);
    window.draw(overlay);
    
    // Note: For a complete implementation, you'd load fonts and render text
    // This basic version shows the concept
}

// Getter methods - ENCAPSULATION
int Board::getWidth() const {
    return width;
}

int Board::getHeight() const {
    return height;
}

int Board::getCellSize() const {
    return cellSize;
}
