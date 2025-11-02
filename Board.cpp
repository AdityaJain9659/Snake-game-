#include "Board.h"
#include "Snake.h"
#include "Food.h"
#include <iostream>
#include <cstdlib>

#ifdef _WIN32
    #include <windows.h>
    #include <conio.h>
#else
    #include <curses.h>
#endif

// Constructor - ENCAPSULATION: Initializes private members
Board::Board(int width, int height) : width(width), height(height) {
    // Allocate 2D array for grid
    grid = new char*[height];
    for (int i = 0; i < height; i++) {
        grid[i] = new char[width];
    }
    clearGrid();
}

// Destructor - ENCAPSULATION: Clean up allocated memory
Board::~Board() {
    for (int i = 0; i < height; i++) {
        delete[] grid[i];
    }
    delete[] grid;
}

// ENCAPSULATION: Private helper method to clear the grid
void Board::clearGrid() {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            grid[i][j] = ' ';  // Empty space
        }
    }
}

// ENCAPSULATION: Draw snake and food on the board
void Board::draw(const Snake& snake, const Food& food) {
    clearGrid();
    
    // Draw snake body
    const auto& body = snake.getBody();
    for (size_t i = 0; i < body.size(); i++) {
        int x = body[i].first;
        int y = body[i].second;
        
        if (x >= 0 && x < width && y >= 0 && y < height) {
            if (i == 0) {
                grid[y][x] = 'O';  // Head
            } else {
                grid[y][x] = 'o';  // Body
            }
        }
    }
    
    // Draw food (if not consumed)
    if (!food.isConsumed()) {
        int foodX = food.getX();
        int foodY = food.getY();
        if (foodX >= 0 && foodX < width && foodY >= 0 && foodY < height) {
            grid[foodY][foodX] = '*';  // Food symbol
        }
    }
}

// ENCAPSULATION: Display the board with borders and score
void Board::display(int score) {
    clearScreen();
    
    // Top border
    std::cout << "+";
    for (int i = 0; i < width; i++) {
        std::cout << "-";
    }
    std::cout << "+\n";
    
    // Board content
    for (int i = 0; i < height; i++) {
        std::cout << "|";
        for (int j = 0; j < width; j++) {
            std::cout << grid[i][j];
        }
        std::cout << "|\n";
    }
    
    // Bottom border
    std::cout << "+";
    for (int i = 0; i < width; i++) {
        std::cout << "-";
    }
    std::cout << "+\n";
    
    // Display score
    std::cout << "Score: " << score << "\n";
    std::cout << "Use W/A/S/D to move. Press 'Q' to quit.\n";
}

// ENCAPSULATION: Clear console screen (platform-specific)
void Board::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Getter methods - ENCAPSULATION
int Board::getWidth() const {
    return width;
}

int Board::getHeight() const {
    return height;
}

