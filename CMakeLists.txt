cmake_minimum_required(VERSION 3.15)
project(SnakeGame)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SFML
find_package(SFML 2.5 COMPONENTS system window graphics REQUIRED)

# Source files
set(SOURCES
    main.cpp
    Entity.cpp
    Snake.cpp
    Food.cpp
    Board.cpp
    Game.cpp
)

set(HEADERS
    Entity.h
    Snake.h
    Food.h
    Board.h
    Game.h
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Link SFML libraries
target_link_libraries(${PROJECT_NAME}
    SFML::System
    SFML::Window
    SFML::Graphics
)

# Include directories (if needed)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Platform-specific settings
# Note: SFML DLLs should be copied manually from SFML installation to output directory
# or set SFML_DIR environment variable to point to SFML installation

# Print configuration info
message(STATUS "SFML found: ${SFML_FOUND}")
message(STATUS "SFML include dir: ${SFML_INCLUDE_DIR}")
message(STATUS "SFML libraries: ${SFML_LIBRARIES}")

