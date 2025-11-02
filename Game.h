#ifndef GAME_H
#define GAME_H

#include "Snake.h"
#include "Food.h"
#include "Board.h"

// Game class demonstrates ENCAPSULATION
// Controls the main game loop, timing, score, and game state
class Game {
private:
    // ENCAPSULATION: Private members for game state
    Snake snake;        // Snake object
    Food food;          // Food object
    Board board;       // Board object
    int score;          // Current score
    bool gameOver;      // Game over flag
    bool gameRunning;   // Game running flag
    
    // ENCAPSULATION: Private methods
    void handleInput();           // Handle keyboard input
    void update();                // Update game state
    void render();                // Render game
    void checkCollisions();       // Check for collisions
    void checkFoodCollision();    // Check if snake ate food
    char getInput();              // Get keyboard input (non-blocking)
    
public:
    // Constructor
    Game(int boardWidth = 20, int boardHeight = 20);
    
    // ENCAPSULATION: Public method to start the game
    void run();                   // Main game loop
    void showGameOver();          // Display game over screen
    bool isGameOver() const;      // Getter method
    int getScore() const;         // Getter method
};

#endif // GAME_H

