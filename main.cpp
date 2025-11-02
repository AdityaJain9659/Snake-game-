#include "Game.h"
#include <iostream>

// Main function - Entry point of the program
int main() {
    try {
        // ENCAPSULATION: Creating Game object which encapsulates all game logic
        // The game object manages its own internal state (snake, food, board, score)
        Game game(20, 20);  // Create game with 20x20 board
        
        // Start the game - all game logic is encapsulated within the Game class
        game.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}

/* 
 * OOP CONCEPTS DEMONSTRATION SUMMARY:
 * 
 * 1. ENCAPSULATION: All classes hide their internal data (private members) 
 *    and expose controlled access through public methods.
 * 
 * 2. INHERITANCE: Snake and Food inherit from Entity base class, 
 *    inheriting common functionality (position, getters/setters).
 * 
 * 3. POLYMORPHISM: Snake and Food override virtual methods (update(), draw()) 
 *    from Entity, allowing the Game class to work with Entity pointers/references 
 *    and call the appropriate derived class methods.
 */
