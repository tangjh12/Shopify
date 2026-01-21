#ifndef ROBOT_H
#define ROBOT_H

#include <set>
#include <utility>

// Direction enum: Right, Up, Left, Down
enum Direction {
    RIGHT = 0,
    UP = 1,
    LEFT = 2,
    DOWN = 3
};

class Robot {
private:
    int x;          // Current x position
    int y;          // Current y position
    Direction dir;  // Current direction
    std::set<std::pair<int, int>> obstacles;  // Set of obstacle positions
    
    // Check if a position has an obstacle
    bool is_obstacle(int check_x, int check_y) const;
    
    // Get next position in given direction
    std::pair<int, int> get_next_position(Direction direction) const;

public:
    // Constructor: starts at origin (0, 0) facing right
    Robot();
    
    // Add an obstacle at the given position
    void add_obstacle(int obstacle_x, int obstacle_y);
    
    // Move one unit forward in the current direction
    // Returns true if movement was successful, false if blocked
    bool move_forward();
    
    // Change the robot's direction
    void turn(Direction new_direction);
    
    // Turn 90 degrees clockwise
    void turn_90_clockwise();
    
    // Turn 90 degrees counter-clockwise
    void turn_90_counter_clockwise();
    
    // Print the current status of the robot
    void print_status() const;
    
    // Getters for position and direction
    int getX() const;
    int getY() const;
    Direction getDirection() const;
};

#endif // ROBOT_H
