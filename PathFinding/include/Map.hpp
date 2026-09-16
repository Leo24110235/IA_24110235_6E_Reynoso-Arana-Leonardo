#ifndef MAP_HPP
#define MAP_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <optional>

class Map {
public:
    static const int COLS = 15;
    static const int ROWS = 10;
    static const int TILE_SIZE = 48;

    Map();
    bool load(const std::string& texturePath);
    void draw(sf::RenderWindow& window);
    const std::vector<std::vector<int>>& getGrid() const; // Solo declaración

private:
    sf::Texture mapTexture;
    std::optional<sf::Sprite> mapSprite;
    std::vector<std::vector<int>> grid;
};

#endif