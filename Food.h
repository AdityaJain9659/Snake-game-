#ifndef FOOD_H
#define FOOD_H

#include "Entity.h"

// Forward declaration (demonstrates proper header design)
class Snake;

// INHERITANCE: Food inherits from Entity base class
class Food : public Entity {
private:
    // ENCAPSULATION: Private member to track if food has been consumed
    bool consumed;

public:
    // Constructor
    Food(int x = 0, int y = 0);
    
    // POLYMORPHISM: Override virtual methods from Entity base class
    void update() override;  // Food position updates when consumed
    void draw() override;    // Draw food (handled by Board class)
    
    // ENCAPSULATION: Public methods for food management
    void generateNewPosition(int boardWidth, int boardHeight, const Snake& snake);  // Generate random position
    bool isConsumed() const;     // Check if food has been eaten
    void consume();              // Mark food as consumed
    void reset();                // Reset food state
};

#endif // FOOD_H

