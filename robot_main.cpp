#include "robot.h"
#include <iostream>
#include <string>
#include <algorithm>
#include <random>
#include <vector>
#include <set>

// Convert string to uppercase
std::string to_upper(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

void print_help() {
    std::cout << "Command the robot with:\n";
    std::cout << "  L - turn left\n";
    std::cout << "  R - turn right\n";
    std::cout << "  M - move forward\n";
    std::cout << "  ? - this message\n";
    std::cout << "  Q - quit\n";
}

int main() {
    Robot robot;
    std::string input;
    
    // Random obstacle generation
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(-3, 3);  // Generate obstacles within radius 3
    
    // Generate 5-8 random obstacles close to origin
    std::uniform_int_distribution<> num_obstacles_dis(5, 8);
    int num_obstacles = num_obstacles_dis(gen);
    
    std::set<std::pair<int, int>> obstacle_set;
    std::vector<std::pair<int, int>> obstacles;
    
    // Generate obstacles, ensuring we don't place one at origin (0, 0)
    while (obstacle_set.size() < num_obstacles) {
        int x = dis(gen);
        int y = dis(gen);
        
        // Skip origin where robot starts
        if (x == 0 && y == 0) {
            continue;
        }
        
        std::pair<int, int> obstacle = std::make_pair(x, y);
        if (obstacle_set.find(obstacle) == obstacle_set.end()) {
            obstacle_set.insert(obstacle);
            obstacles.push_back(obstacle);
            robot.add_obstacle(x, y);
        }
    }
    
    // Print obstacle locations
    std::cout << "Hello! Robot coming online.\n";
    std::cout << "Obstacles placed at: ";
    for (size_t i = 0; i < obstacles.size(); i++) {
        std::cout << "(" << obstacles[i].first << ", " << obstacles[i].second << ")";
        if (i < obstacles.size() - 1) {
            std::cout << ", ";
        }
    }
    std::cout << "\n";
    print_help();
    
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);
        input = to_upper(input);
        
        // Handle empty input
        if (input.empty()) {
            continue;
        }
        
        // Process each character in the input string
        bool stopped_by_obstacle = false;
        for (char command : input) {
            // Skip whitespace
            if (command == ' ' || command == '\t') {
                continue;
            }
            
            // Stop processing if robot hit an obstacle
            if (stopped_by_obstacle) {
                break;
            }
            
            switch (command) {
                case 'L':
                    robot.turn_90_counter_clockwise();
                    robot.print_status();
                    break;
                case 'R':
                    robot.turn_90_clockwise();
                    robot.print_status();
                    break;
                case 'M':
                    if (!robot.move_forward()) {
                        std::cout << "Robot cannot move forward. Obstacle detected.\n";
                        stopped_by_obstacle = true;
                    } else {
                        robot.print_status();
                    }
                    break;
                case '?':
                    print_help();
                    break;
                case 'Q':
                    return 0;
                default:
                    std::cout << "Unknown command: " << command << ". Type ? for help.\n";
                    break;
            }
        }
    }
    
    return 0;
}
