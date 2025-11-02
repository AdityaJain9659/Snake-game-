# C++ Snake Game - Object-Oriented Programming Demonstration

A console-based Snake Game implemented in C++ that demonstrates core Object-Oriented Programming (OOP) principles including **Encapsulation**, **Inheritance**, and **Polymorphism**.

## Project Structure

```
Snake-game-/
├── Entity.h          # Base class (demonstrates Inheritance)
├── Entity.cpp        
├── Snake.h           # Derived class (inherits from Entity)
├── Snake.cpp         
├── Food.h            # Derived class (inherits from Entity)
├── Food.cpp          
├── Board.h           # Board rendering class
├── Board.cpp         
├── Game.h            # Main game controller
├── Game.cpp          
├── main.cpp          # Program entry point
└── README.md         # This file
```

## Compilation and Execution

### Windows (using g++)
```bash
g++ -std=c++11 *.cpp -o snake_game.exe
snake_game.exe
```

### Linux/Mac (using g++)
```bash
g++ -std=c++11 *.cpp -o snake_game
./snake_game
```

**Note**: On Windows, you may need to link additional libraries for keyboard input. The code includes Windows-specific headers (`conio.h`, `windows.h`) for non-blocking input.

## Game Controls

- **W** - Move Up
- **S** - Move Down
- **A** - Move Left
- **D** - Move Right
- **Q** - Quit Game

## OOP Concepts Implementation

### 1. **Encapsulation**

Encapsulation is demonstrated throughout the codebase by hiding internal implementation details and providing controlled access through public interfaces.

**Examples:**
- **Entity Class**: Private members `x` and `y` are accessed only through public getters (`getX()`, `getY()`) and setters (`setPosition()`).
- **Snake Class**: Internal state like `body`, `direction`, and `length` are private. External code can only modify the snake's direction through `changeDirection()`, which includes validation to prevent invalid moves.
- **Game Class**: Game state (`score`, `gameOver`, `gameRunning`) is private. External code cannot directly modify these values, maintaining data integrity.
- **Board Class**: The internal `grid` array is private. External code renders through the `draw()` method, which manages the grid internally.

**Location in Code:**
- `Entity.h/cpp`: Lines with private members and public getters/setters
- `Snake.h/cpp`: Private `body`, `direction` with controlled access methods
- `Game.h/cpp`: Private game state variables

### 2. **Inheritance**

Inheritance allows derived classes to inherit properties and methods from a base class, promoting code reuse and establishing an "is-a" relationship.

**Implementation:**
- **Base Class**: `Entity` defines common properties (x, y coordinates) and virtual methods (`update()`, `draw()`).
- **Derived Classes**: 
  - `Snake : public Entity` - Inherits position and base methods, adds snake-specific functionality (body segments, direction, collision detection).
  - `Food : public Entity` - Inherits position and base methods, adds food-specific functionality (consumption tracking, random positioning).

**Benefits:**
- Code reuse: Both Snake and Food share common position management from Entity.
- Polymorphic behavior: Both can be treated as Entity objects.
- Extensibility: New entity types can be added by inheriting from Entity.

**Location in Code:**
- `Snake.h`: `class Snake : public Entity`
- `Food.h`: `class Food : public Entity`
- Both classes inherit `getX()`, `getY()`, `setPosition()` from Entity

### 3. **Polymorphism**

Polymorphism allows objects of different classes to be treated through the same interface, with the appropriate method implementation being called at runtime.

**Implementation:**
- **Virtual Methods**: The base `Entity` class declares virtual methods `update()` and `draw()`.
- **Method Overriding**: 
  - `Snake::update()` moves the snake's body based on direction.
  - `Food::update()` handles food state updates (though food doesn't move, the interface allows polymorphic calls).
  - Both classes can be updated using the same `update()` call syntax.

**Runtime Polymorphism:**
While the current implementation doesn't use Entity pointers/references directly for polymorphism, the structure supports it. The Game class calls `snake.update()` and `food.update()`, which internally use the overridden methods. In a more complex implementation, you could have:
```cpp
Entity* entities[] = {&snake, &food};
for (auto* entity : entities) {
    entity->update();  // Calls Snake::update() or Food::update() based on type
}
```

**Location in Code:**
- `Entity.h`: Virtual method declarations (`virtual void update()`, `virtual void draw()`)
- `Snake.cpp`: Overridden `update()` method
- `Food.cpp`: Overridden `update()` method
- `Game.cpp`: Calls to `snake.update()` and `food.update()` demonstrating polymorphic interface

## Design Patterns and Best Practices

1. **Separation of Concerns**: Each class has a single responsibility:
   - `Game`: Game loop and state management
   - `Snake`: Snake logic and collision
   - `Food`: Food positioning and consumption
   - `Board`: Rendering and display

2. **Virtual Destructor**: `Entity` uses a virtual destructor (`virtual ~Entity() = default`), which is essential when working with polymorphic base classes.

3. **Const Correctness**: Methods that don't modify object state are marked `const` (e.g., `getX() const`, `isConsumed() const`).

4. **Encapsulation**: All classes use private data members with public interfaces, preventing external code from directly manipulating internal state.

## How OOP Principles Enhance the Design

1. **Maintainability**: Changes to Snake or Food behavior can be made within their respective classes without affecting other parts of the code.
2. **Extensibility**: New game entities (e.g., obstacles, power-ups) can be added by inheriting from Entity and implementing required methods.
3. **Testability**: Each class can be tested independently due to encapsulation and clear interfaces.
4. **Code Reuse**: Common functionality (position management) is defined once in Entity and reused by Snake and Food.

---

**Project Purpose**: This implementation serves as a comprehensive demonstration of OOP principles suitable for academic or learning purposes, with clear inline comments identifying where each concept is applied.

