#pragma once
#include <vector>
#include <SFML/System/Vector2.hpp>
#include "Node.hpp"

class AStar {
public:
    static std::vector<sf::Vector2i> findPath(
        sf::Vector2i start, 
        sf::Vector2i target, 
        const std::vector<std::vector<int>>& grid, 
        int width, 
        int height
    );

private:
    static int calculateDistance(Node* a, Node* b);
    static bool isValid(int x, int y, int width, int height, const std::vector<std::vector<int>>& grid);
};