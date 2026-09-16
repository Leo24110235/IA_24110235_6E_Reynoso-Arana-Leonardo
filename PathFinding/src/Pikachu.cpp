#include "Pikachu.hpp"
#include "Map.hpp"
#include <iostream>
#include <cmath>

Pikachu::Pikachu()     
    : gridPos(2, 1), 
      pixelPos(2 * Map::TILE_SIZE, 1 * Map::TILE_SIZE), // <-- Cambiar el primer 1 por un 2
      speed(120.0f), 
      dir(DOWN), 
      currentFrame(0), 
      frameTimer(0.0f), 
      frameDuration(0.15f), 
      currentPathIdx(0) {
}

bool Pikachu::load() {
    std::string files[4][3] = {
        {"assets/pikachu_fontral.png", "assets/pikachu_fontral_2.png", "assets/pikachu_fontral_3.png"}, // DOWN
        {"assets/pikachu_izq.png",     "assets/pikachu_izq_2.png",     "assets/pikachu_izq_3.png"},     // LEFT
        {"assets/pikachu_der.png",     "assets/pikachu_der_2.png",     "assets/pikachu_der_3.png"},     // RIGHT
        {"assets/pikachu_atras.png",   "assets/pikachu_atras_2.png",   "assets/pikachu_atras_3.png"}    // UP
    };

    for (int d = 0; d < 4; ++d) {
        for (int f = 0; f < 3; ++f) {
            if (!textures[d][f].loadFromFile(files[d][f])) {
                std::cerr << "Error al cargar la textura: " << files[d][f] << std::endl;
                return false;
            }
        }
    }

    sprite.emplace(textures[DOWN][0]);
    
    // Escalar la imagen al tamaño exacto de la casilla (48px)
    sf::Vector2u texSize = textures[DOWN][0].getSize();
    float scaleX = static_cast<float>(Map::TILE_SIZE) / texSize.x;
    float scaleY = static_cast<float>(Map::TILE_SIZE) / texSize.y;
    sprite->setScale({scaleX, scaleY});

    sprite->setPosition(pixelPos);
    return true;
}

void Pikachu::setPath(const std::vector<sf::Vector2i>& newPath) {
    path = newPath;
    currentPathIdx = 0;
}

sf::Vector2i Pikachu::getGridPosition() const {
    return gridPos;
}

void Pikachu::update(float deltaTime) {
    if (path.empty() || currentPathIdx >= path.size()) {
        if (sprite.has_value()) {
            sprite->setTexture(textures[dir][0], true);
            
            sf::Vector2u texSize = textures[dir][0].getSize();
            sprite->setScale({
                static_cast<float>(Map::TILE_SIZE) / texSize.x,
                static_cast<float>(Map::TILE_SIZE) / texSize.y
            });
            sprite->setPosition(pixelPos);
        }
        return;
    }

    sf::Vector2i targetGrid = path[currentPathIdx];
    sf::Vector2f targetPixel(targetGrid.x * Map::TILE_SIZE, targetGrid.y * Map::TILE_SIZE);

    sf::Vector2f direction = targetPixel - pixelPos;
    float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    if (distance < 2.0f) {
        pixelPos = targetPixel;
        gridPos = targetGrid;
        currentPathIdx++;
    } else {
        direction /= distance;
        pixelPos += direction * speed * deltaTime;

        if (std::abs(direction.x) > std::abs(direction.y)) {
            dir = (direction.x > 0) ? RIGHT : LEFT;
        } else {
            dir = (direction.y > 0) ? DOWN : UP;
        }

        frameTimer += deltaTime;
        if (frameTimer >= frameDuration) {
            frameTimer = 0.0f;
            currentFrame = (currentFrame + 1) % 3;
        }
    }

    if (sprite.has_value()) {
        sprite->setTexture(textures[dir][currentFrame], true);
        
        sf::Vector2u texSize = textures[dir][currentFrame].getSize();
        sprite->setScale({
            static_cast<float>(Map::TILE_SIZE) / texSize.x,
            static_cast<float>(Map::TILE_SIZE) / texSize.y
        });
        sprite->setPosition(pixelPos);
    }
}

void Pikachu::draw(sf::RenderWindow& window) {
    if (sprite.has_value()) {
        window.draw(*sprite);
    }
}