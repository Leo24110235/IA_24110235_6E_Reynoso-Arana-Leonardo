#include "Map.hpp"
#include <iostream>

Map::Map() {
    // Matriz del mapa (0 = transitable, 1 = obstáculo)
    grid = {
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 1, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0},
        {1, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 0},
        {1, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1},
        {1, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0},
        {1, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 1, 1, 0, 1},
        {1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 1},
        {1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 0, 1},
        {1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0},
        {1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 1}
    };
}

bool Map::load(const std::string& texturePath) {
    if (!mapTexture.loadFromFile(texturePath)) {
        std::cerr << "Error al cargar la textura del mapa: " << texturePath << std::endl;
        return false;
    }
    // Inicializar el sprite con la textura cargada
    mapSprite.emplace(mapTexture);
    return true;
}

void Map::draw(sf::RenderWindow& window) {
    if (mapSprite.has_value()) {
        window.draw(*mapSprite);
    }
}

const std::vector<std::vector<int>>& Map::getGrid() const {
    return grid;
}