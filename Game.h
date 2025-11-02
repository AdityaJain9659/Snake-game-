#ifndef GAME_H
#define GAME_H

#include "Snake.h"
#include "Food.h"
#include "Board.h"
#include <SFML/Graphics.hpp>

// Game class demonstrates ENCAPSULATION
// Controls the main game loop, timing, score, and game state using SFML
class Game {
private:
    // ENCAPSULATION: Private members for game state
    sf::RenderWindow window;  // SFML window
    Snake snake;              // Snake object
    Food food;                // Food object
    Board board;              // Board object
    int score;                // Current score
    bool gameOver;            // Game over flag
    bool gameRunning;         // Game running flag
    sf::Font font;            // Font for text rendering
    bool fontLoaded;          // Flag to check if font is loaded
    
    // ENCAPSULATION: Private methods
    void handleInput(const sf::Event& event);  // Handle keyboard input
    void update();                              // Update game state
    void render();                              // Render game
    void renderUI();                            // Render UI (score, instructions)
    void renderGameOver();                      // Render game over screen
    void checkCollisions();                     // Check for collisions
    void checkFoodCollision();                  // Check if snake ate food
    void initializeFont();                     // Initialize font (optional)
    
public:
    // Constructor
    Game(int boardWidth = 20, int boardHeight = 20);
    
    // Destructor
    ~Game();
    
    // ENCAPSULATION: Public method to start the game
    void run();                   // Main game loop
    bool isGameOver() const;      // Getter method
    int getScore() const;         // Getter method
};

#endif // GAME_H
