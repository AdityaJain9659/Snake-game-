#include "Game.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <SFML/Graphics.hpp>

// Constructor - ENCAPSULATION: Initializes game state
Game::Game(int boardWidth, int boardHeight) 
    : snake(boardWidth / 2, boardHeight / 2),  // Start snake in center
      food(5, 5),
      board(boardWidth, boardHeight),
      score(0),
      gameOver(false),
      gameRunning(true),
      fontLoaded(false) {
    
    // Initialize random seed for food generation
    srand(static_cast<unsigned int>(time(nullptr)));
    
    // Generate initial food position
    food.generateNewPosition(boardWidth, boardHeight, snake);
    
    // Create SFML window
    int windowWidth = boardWidth * board.getCellSize();
    int windowHeight = boardHeight * board.getCellSize() + 100;  // Extra space for UI
    window.create(sf::VideoMode(windowWidth, windowHeight), "Snake Game - OOP Project");
    window.setFramerateLimit(10);  // Control game speed (lower = slower)
    
    // Initialize font (optional - for text rendering)
    initializeFont();
}

// Destructor
Game::~Game() {
    // SFML window will close automatically
}

// ENCAPSULATION: Initialize font (optional feature)
void Game::initializeFont() {
    fontLoaded = false;
    
    // Try to load a default system font
    // On Windows, try common font paths
    #ifdef _WIN32
        // Try multiple Windows font locations and names
        const char* fontPaths[] = {
            "C:/Windows/Fonts/arial.ttf",
            "C:/Windows/Fonts/Arial.ttf",
            "C:/Windows/Fonts/ARIAL.TTF",
            "C:/Windows/Fonts/calibri.ttf",
            "C:/Windows/Fonts/Calibri.ttf",
            "C:/Windows/Fonts/tahoma.ttf",
            "C:/Windows/Fonts/Tahoma.ttf",
            "C:/Windows/Fonts/msyh.ttf",  // Microsoft YaHei (common Chinese font, but also available)
            nullptr
        };
        
        for (int i = 0; fontPaths[i] != nullptr; i++) {
            if (font.loadFromFile(fontPaths[i])) {
                fontLoaded = true;
                break;
            }
        }
    #else
        // For Linux/Mac, try common paths
        if (font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
            fontLoaded = true;
        } else if (font.loadFromFile("/usr/share/fonts/TTF/DejaVuSans.ttf")) {
            fontLoaded = true;
        }
    #endif
    
    // If font not loaded, we'll use visual indicators instead
    // The game will still be playable, just without text
}

// ENCAPSULATION: Handle keyboard input using SFML events
void Game::handleInput(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (!gameOver) {
            switch (event.key.code) {
                case sf::Keyboard::Up:
                case sf::Keyboard::W:
                    snake.changeDirection('U');  // Up
                    break;
                case sf::Keyboard::Down:
                case sf::Keyboard::S:
                    snake.changeDirection('D');  // Down
                    break;
                case sf::Keyboard::Left:
                case sf::Keyboard::A:
                    snake.changeDirection('L');  // Left
                    break;
                case sf::Keyboard::Right:
                case sf::Keyboard::D:
                    snake.changeDirection('R');  // Right
                    break;
                default:
                    break;
            }
        }
        
        // Handle restart or quit
        if (event.key.code == sf::Keyboard::R && gameOver) {
            // Restart game
            gameOver = false;
            score = 0;
            snake = Snake(board.getWidth() / 2, board.getHeight() / 2);
            food.generateNewPosition(board.getWidth(), board.getHeight(), snake);
        }
        
        if (event.key.code == sf::Keyboard::Q || event.key.code == sf::Keyboard::Escape) {
            gameRunning = false;
        }
    }
    
    // Handle window close
    if (event.type == sf::Event::Closed) {
        gameRunning = false;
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

// ENCAPSULATION: Render UI elements (score, instructions)
void Game::renderUI() {
    // Score display background
    sf::RectangleShape uiBackground(sf::Vector2f(board.getWidth() * board.getCellSize(), 50));
    uiBackground.setFillColor(sf::Color(20, 20, 20));
    uiBackground.setPosition(0, 0);
    window.draw(uiBackground);
    
    // Render score text if font is loaded
    if (fontLoaded) {
        std::stringstream ss;
        ss << "Score: " << score;
        sf::Text scoreText(ss.str(), font, 24);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setPosition(10, 10);
        window.draw(scoreText);
        
        // Instructions
        sf::Text instructionText("Arrow Keys / WASD to Move | Q to Quit", font, 14);
        instructionText.setFillColor(sf::Color(150, 150, 150));
        instructionText.setPosition(10, 35);
        window.draw(instructionText);
    } else {
        // Visual score indicator (without font) - using colored rectangles
        // Score label background
        sf::RectangleShape scoreLabel(sf::Vector2f(100, 25));
        scoreLabel.setFillColor(sf::Color(40, 40, 60));
        scoreLabel.setPosition(10, 12);
        window.draw(scoreLabel);
        
        // Score value background (changes color based on score)
        int scoreWidth = std::min(score * 2 + 30, 150);
        sf::RectangleShape scoreValue(sf::Vector2f(scoreWidth, 25));
        scoreValue.setFillColor(sf::Color(0, 150 + score % 100, 0));
        scoreValue.setPosition(120, 12);
        window.draw(scoreValue);
        
        // Score number visual representation (simple bars)
        int scoreDigits = score;
        for (int i = 0; i < 3 && scoreDigits > 0; i++) {
            int digit = scoreDigits % 10;
            for (int j = 0; j < digit && j < 5; j++) {
                sf::RectangleShape bar(sf::Vector2f(8, 2));
                bar.setFillColor(sf::Color::Yellow);
                bar.setPosition(280 + i * 12, 20 + j * 3);
                window.draw(bar);
            }
            scoreDigits /= 10;
        }
    }
}

// ENCAPSULATION: Render the game
void Game::render() {
    window.clear(sf::Color(30, 30, 30));  // Clear with background color
    
    if (!gameOver && gameRunning) {
        // Render game board
        board.render(window, snake, food, score);
        renderUI();
    } else if (gameOver) {
        renderGameOver();
    }
    
    window.display();
}

// ENCAPSULATION: Render game over screen
void Game::renderGameOver() {
    // First render the game board in background
    board.render(window, snake, food, score);
    
    // Dark overlay
    sf::RectangleShape overlay(sf::Vector2f(
        board.getWidth() * board.getCellSize(),
        board.getHeight() * board.getCellSize() + 100));
    overlay.setFillColor(sf::Color(0, 0, 0, 200));
    overlay.setPosition(0, 0);
    window.draw(overlay);
    
    // Game Over text area
    int centerX = board.getWidth() * board.getCellSize() / 2;
    int centerY = (board.getHeight() * board.getCellSize() + 100) / 2;
    
    sf::RectangleShape gameOverBox(sf::Vector2f(300, 200));
    gameOverBox.setFillColor(sf::Color(40, 40, 60));
    gameOverBox.setOutlineColor(sf::Color::White);
    gameOverBox.setOutlineThickness(3.0f);
    gameOverBox.setPosition(centerX - 150, centerY - 100);
    window.draw(gameOverBox);
    
    // Render text if font is loaded
    if (fontLoaded) {
        // Game Over title
        sf::Text gameOverText("GAME OVER", font, 36);
        gameOverText.setFillColor(sf::Color::Red);
        gameOverText.setStyle(sf::Text::Bold);
        // Center the text properly
        sf::FloatRect textBounds = gameOverText.getLocalBounds();
        gameOverText.setPosition(centerX - textBounds.width / 2, centerY - 80);
        window.draw(gameOverText);
        
        // Final score
        std::stringstream ss;
        ss << "Final Score: " << score;
        sf::Text scoreText(ss.str(), font, 24);
        scoreText.setFillColor(sf::Color::White);
        textBounds = scoreText.getLocalBounds();
        scoreText.setPosition(centerX - textBounds.width / 2, centerY - 30);
        window.draw(scoreText);
        
        // Restart instructions
        sf::Text restartText("Press R to Restart | Q to Quit", font, 16);
        restartText.setFillColor(sf::Color::Yellow);
        textBounds = restartText.getLocalBounds();
        restartText.setPosition(centerX - textBounds.width / 2, centerY + 30);
        window.draw(restartText);
    } else {
        // Visual indicators when font is not available
        // Draw some shapes to indicate game over state
        sf::CircleShape indicator1(8);
        indicator1.setFillColor(sf::Color::Red);
        indicator1.setPosition(centerX - 80, centerY - 70);
        window.draw(indicator1);
        
        sf::CircleShape indicator2(8);
        indicator2.setFillColor(sf::Color::Red);
        indicator2.setPosition(centerX + 60, centerY - 70);
        window.draw(indicator2);
        
        // Simple bar indicator for score
        int barWidth = std::min(score / 2, 200);
        sf::RectangleShape scoreBar(sf::Vector2f(barWidth, 10));
        scoreBar.setFillColor(sf::Color::Yellow);
        scoreBar.setPosition(centerX - barWidth / 2, centerY - 20);
        window.draw(scoreBar);
    }
}

// ENCAPSULATION: Main game loop using SFML
void Game::run() {
    sf::Clock clock;
    
    // Main game loop
    while (window.isOpen() && gameRunning) {
        // Handle events
        sf::Event event;
        while (window.pollEvent(event)) {
            handleInput(event);
        }
        
        // Update game logic
        update();
        
        // Render everything
        render();
    }
}

// Getter methods - ENCAPSULATION
bool Game::isGameOver() const {
    return gameOver;
}

int Game::getScore() const {
    return score;
}
