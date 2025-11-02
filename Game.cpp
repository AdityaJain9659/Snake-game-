#include "Game.h"
#include <iostream>
#include <ctime>
#include <cctype>

#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <fcntl.h>
    #include <chrono>
    #include <thread>
#endif

// Constructor - ENCAPSULATION: Initializes game state
Game::Game(int boardWidth, int boardHeight) 
    : snake(boardWidth / 2, boardHeight / 2),  // Start snake in center
      food(5, 5),
      board(boardWidth, boardHeight),
      score(0),
      gameOver(false),
      gameRunning(true) {
    
    // Initialize random seed for food generation
    srand(static_cast<unsigned int>(time(nullptr)));
    
    // Generate initial food position
    food.generateNewPosition(boardWidth, boardHeight, snake);
}

// ENCAPSULATION: Get keyboard input (non-blocking for Windows)
char Game::getInput() {
#ifdef _WIN32
    if (_kbhit()) {
        char ch = _getch();
        return toupper(ch);  // Convert to uppercase for easier comparison
    }
    return 0;
#else
    // For Linux/Mac, use termios (simplified version - would need more setup for full non-blocking)
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return toupper(ch);
#endif
}

// ENCAPSULATION: Handle keyboard input
void Game::handleInput() {
    char input = getInput();
    
    if (input != 0) {
        switch (input) {
            case 'W':
                snake.changeDirection('U');  // Up
                break;
            case 'S':
                snake.changeDirection('D');  // Down
                break;
            case 'A':
                snake.changeDirection('L');  // Left
                break;
            case 'D':
                snake.changeDirection('R');  // Right
                break;
            case 'Q':
                gameRunning = false;
                break;
        }
    }
}

// ENCAPSULATION: Check if snake collided with food
void Game::checkFoodCollision() {
    std::pair<int, int> head = snake.getHead();
    
    if (head.first == food.getX() && head.second == food.getY()) {
        // Snake ate food
        snake.grow();           // Grow the snake
        score += 10;            // Increase score
        food.consume();         // Mark food as consumed
        // Generate new food position
        food.generateNewPosition(board.getWidth(), board.getHeight(), snake);
    }
}

// ENCAPSULATION: Check for collisions (walls and self)
void Game::checkCollisions() {
    // Check wall collision
    if (snake.checkCollision(board.getWidth(), board.getHeight())) {
        gameOver = true;
        return;
    }
    
    // Check self collision
    if (snake.checkSelfCollision()) {
        gameOver = true;
        return;
    }
}

// ENCAPSULATION: Update game state
void Game::update() {
    if (!gameOver && gameRunning) {
        // POLYMORPHISM: Call update on Entity-derived objects
        snake.update();  // Update snake position
        food.update();   // Update food state (though food doesn't move)
        
        // Check collisions
        checkFoodCollision();
        checkCollisions();
    }
}

// ENCAPSULATION: Render the game
void Game::render() {
    if (!gameOver && gameRunning) {
        // POLYMORPHISM: Board uses Entity-derived objects through their interfaces
        board.draw(snake, food);
        board.display(score);
    }
}

// ENCAPSULATION: Display game over screen
void Game::showGameOver() {
    board.clearScreen();
    std::cout << "\n";
    std::cout << "================================\n";
    std::cout << "         GAME OVER!\n";
    std::cout << "================================\n";
    std::cout << "      Final Score: " << score << "\n";
    std::cout << "================================\n";
    std::cout << "\n";
}

// ENCAPSULATION: Main game loop
void Game::run() {
    std::cout << "Snake Game - OOP Demonstration\n";
    std::cout << "Press any key to start...\n";
    getInput();
    
    // Main game loop
    while (gameRunning && !gameOver) {
        handleInput();        // Handle user input
        update();             // Update game state
        render();             // Render game
        
        // Control game speed (delay between frames)
#ifdef _WIN32
        Sleep(150);  // Windows-specific sleep (milliseconds)
#else
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
#endif
    }
    
    // Show game over screen
    if (gameOver) {
        showGameOver();
    }
}

// Getter methods - ENCAPSULATION
bool Game::isGameOver() const {
    return gameOver;
}

int Game::getScore() const {
    return score;
}

