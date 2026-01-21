#include "robot.h"
#include <iostream>
#include <string>

// Constructor: initialize robot at origin (0, 0) facing right
Robot::Robot() : x(0), y(0), dir(RIGHT) {}

// Add an obstacle at the given position
void Robot::add_obstacle(int obstacle_x, int obstacle_y) {
    obstacles.insert(std::make_pair(obstacle_x, obstacle_y));
}

// Check if a position has an obstacle
bool Robot::is_obstacle(int check_x, int check_y) const {
    return obstacles.find(std::make_pair(check_x, check_y)) != obstacles.end();
}

// Get next position in given direction
std::pair<int, int> Robot::get_next_position(Direction direction) const {
    int next_x = x;
    int next_y = y;
    
    switch (direction) {
        case RIGHT:
            next_x += 1;
            break;
        case UP:
            next_y += 1;
            break;
        case LEFT:
            next_x -= 1;
            break;
        case DOWN:
            next_y -= 1;
            break;
    }
    
    return std::make_pair(next_x, next_y);
}

// Move one unit forward in the current direction
// Returns true if movement was successful, false if blocked by obstacle
bool Robot::move_forward() {
    std::pair<int, int> next_pos = get_next_position(dir);
    if (!is_obstacle(next_pos.first, next_pos.second)) {
        x = next_pos.first;
        y = next_pos.second;
        return true;
    }
    
    // Obstacle detected, stay in current position
    return false;
}

// Change the robot's direction
void Robot::turn(Direction new_direction) {
    dir = new_direction;
}

// Turn 90 degrees clockwise
// Clockwise rotation: RIGHT → DOWN → LEFT → UP → RIGHT
void Robot::turn_90_clockwise() {
    dir = static_cast<Direction>((dir + 3) % 4);
}

// Turn 90 degrees counter-clockwise
// Counter-clockwise rotation: RIGHT → UP → LEFT → DOWN → RIGHT
void Robot::turn_90_counter_clockwise() {
    dir = static_cast<Direction>((dir + 1) % 4);
}

// Print the current status of the robot
void Robot::print_status() const {
    std::string direction_str;
    switch (dir) {
        case RIGHT:
            direction_str = "East";
            break;
        case UP:
            direction_str = "North";
            break;
        case LEFT:
            direction_str = "West";
            break;
        case DOWN:
            direction_str = "South";
            break;
    }
    std::cout << "Robot at (" << x << ", " << y << ") facing " << direction_str << std::endl;
}

// Getter for x position
int Robot::getX() const {
    return x;
}

// Getter for y position
int Robot::getY() const {
    return y;
}

// Getter for current direction
Direction Robot::getDirection() const {
    return dir;
}
