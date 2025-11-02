#ifndef BOARD_H
#define BOARD_H

#include <string>

// Forward declarations (demonstrates proper header design)
class Snake;
class Food;

// Board class demonstrates ENCAPSULATION
// Handles all rendering/display logic
class Board {
private:
    // ENCAPSULATION: Private members for board dimensions
    int width;
    int height;
    char** grid;  // 2D array representing the game board
    
    // ENCAPSULATION: Private helper method for rendering
    void clearGrid();
    
public:
    // Constructor and destructor
    Board(int width = 20, int height = 20);
    ~Board();
    
    // ENCAPSULATION: Public methods for board operations
    void draw(const Snake& snake, const Food& food);  // Draw snake and food on board
    void display(int score);                          // Display board with score
    void clearScreen();                               // Clear console screen
    int getWidth() const;                             // Getter method
    int getHeight() const;                            // Getter method
};

#endif // BOARD_H

