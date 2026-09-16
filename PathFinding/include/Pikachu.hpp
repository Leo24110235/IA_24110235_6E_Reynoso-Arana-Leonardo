#ifndef PIKACHU_HPP
#define PIKACHU_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <optional>
#include <array>

enum Direction { DOWN, LEFT, RIGHT, UP };

class Pikachu {
public:
    Pikachu();
    bool load(); // Ya no necesita ruta por argumento, carga el conjunto completo
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);

    void setPath(const std::vector<sf::Vector2i>& newPath);
    sf::Vector2i getGridPosition() const;

private:
    // Matriz [Direccion][Frame: 0=Quieto, 1=_2.png, 2=_3.png]
    std::array<std::array<sf::Texture, 3>, 4> textures;
    std::optional<sf::Sprite> sprite;

    sf::Vector2i gridPos;
    sf::Vector2f pixelPos;
    float speed;
    Direction dir;

    int currentFrame;
    float frameTimer;
    float frameDuration;

    std::vector<sf::Vector2i> path;
    size_t currentPathIdx;
};

#endif