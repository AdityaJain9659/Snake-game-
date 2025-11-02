#ifndef BOARD_H
#define BOARD_H

#include <SFML/Graphics.hpp>
#include <string>

// Forward declarations (demonstrates proper header design)
class Snake;
class Food;

// Board class demonstrates ENCAPSULATION
// Handles all rendering/display logic using SFML
class Board {
private:
    // ENCAPSULATION: Private members for board dimensions
    int width;
    int height;
    int cellSize;           // Size of each cell in pixels
    sf::Color backgroundColor;  // Background color
    sf::Color borderColor;      // Border color
    
public:
    // Constructor and destructor
    Board(int width = 20, int height = 20, int cellSize = 30);
    ~Board() = default;
    
    // ENCAPSULATION: Public methods for board operations
    void render(sf::RenderWindow& window, const Snake& snake, const Food& food, int score);  // Render game
    void renderGameOver(sf::RenderWindow& window, int score);  // Render game over screen
    int getWidth() const;                             // Getter method
    int getHeight() const;                            // Getter method
    int getCellSize() const;                          // Getter method
};

#endif // BOARD_H
