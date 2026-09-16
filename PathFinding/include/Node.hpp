#pragma once

struct Node {
    int x, y;
    int gCost; // Costo desde el inicio
    int hCost; // Heurística (distancia al destino)
    Node* parent;

    Node(int _x, int _y, Node* _parent = nullptr) 
        : x(_x), y(_y), gCost(0), hCost(0), parent(_parent) {}

    int getFCost() const { return gCost + hCost; }

    bool operator==(const Node& other) const {
        return x == other.x && y == other.y;
    }
};