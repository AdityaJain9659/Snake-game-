#ifndef ENTITY_H
#define ENTITY_H

// Base class demonstrating INHERITANCE
// Both Snake and Food will inherit from this class
class Entity {
protected:
    // ENCAPSULATION: Protected members accessible only to this class and derived classes
    int x;  // X coordinate
    int y;  // Y coordinate

public:
    // Constructor
    Entity(int x = 0, int y = 0);
    
    // Virtual methods for POLYMORPHISM - can be overridden by derived classes
    virtual ~Entity() = default;  // Virtual destructor (best practice for base classes)
    virtual void update() {}      // Virtual update method - overridden in Snake and Food
    virtual void draw() {}        // Virtual draw method - overridden in Snake and Food
    
    // Getter methods demonstrating ENCAPSULATION (controlled access to private data)
    int getX() const;
    int getY() const;
    
    // Setter methods demonstrating ENCAPSULATION
    void setPosition(int newX, int newY);
};

#endif // ENTITY_H

