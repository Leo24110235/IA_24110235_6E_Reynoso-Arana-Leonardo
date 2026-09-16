#include "AStar.hpp"
#include <cmath>
#include <algorithm>
#include <queue>

int AStar::calculateDistance(Node* a, Node* b) {
    // Distancia Manhattan
    return std::abs(a->x - b->x) + std::abs(a->y - b->y);
}

bool AStar::isValid(int x, int y, int width, int height, const std::vector<std::vector<int>>& grid) {
    // 0 representa camino caminable, 1 representa obstáculo (árbol/roca)
    return (x >= 0 && x < width && y >= 0 && y < height && grid[y][x] == 0);
}

std::vector<sf::Vector2i> AStar::findPath(
    sf::Vector2i start, 
    sf::Vector2i target, 
    const std::vector<std::vector<int>>& grid, 
    int width, 
    int height
) {
    std::vector<sf::Vector2i> path;

    if (!isValid(target.x, target.y, width, height, grid)) {
        return path; // Si el destino es un obstáculo, no hay camino
    }

    Node* startNode = new Node(start.x, start.y);
    Node* targetNode = new Node(target.x, target.y);

    std::vector<Node*> openSet;
    std::vector<Node*> closedSet;

    openSet.push_back(startNode);

    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};

    while (!openSet.empty()) {
        // Encontrar el nodo con menor fCost
        size_t bestIdx = 0;
        for (size_t i = 1; i < openSet.size(); ++i) {
            if (openSet[i]->getFCost() < openSet[bestIdx]->getFCost()) {
                bestIdx = i;
            }
        }

        Node* current = openSet[bestIdx];

        if (*current == *targetNode) {
            Node* temp = current;
            while (temp != nullptr) {
                path.push_back(sf::Vector2i(temp->x, temp->y));
                temp = temp->parent;
            }
            std::reverse(path.begin(), path.end());
            
            for (auto n : openSet) delete n;
            for (auto n : closedSet) delete n;
            delete targetNode;
            return path;
        }

        openSet.erase(openSet.begin() + bestIdx);
        closedSet.push_back(current);

        for (int i = 0; i < 4; ++i) {
            int neighborX = current->x + dx[i];
            int neighborY = current->y + dy[i];

            if (!isValid(neighborX, neighborY, width, height, grid)) continue;

            bool inClosed = false;
            for (auto n : closedSet) {
                if (n->x == neighborX && n->y == neighborY) {
                    inClosed = true;
                    break;
                }
            }
            if (inClosed) continue;

            int newGCost = current->gCost + 1;

            Node* neighbor = nullptr;
            for (auto n : openSet) {
                if (n->x == neighborX && n->y == neighborY) {
                    neighbor = n;
                    break;
                }
            }

            if (neighbor == nullptr) {
                neighbor = new Node(neighborX, neighborY, current);
                neighbor->gCost = newGCost;
                neighbor->hCost = calculateDistance(neighbor, targetNode);
                openSet.push_back(neighbor);
            } else if (newGCost < neighbor->gCost) {
                neighbor->gCost = newGCost;
                neighbor->parent = current;
            }
        }
    }

    for (auto n : openSet) delete n;
    for (auto n : closedSet) delete n;
    delete targetNode;
    return path;
}