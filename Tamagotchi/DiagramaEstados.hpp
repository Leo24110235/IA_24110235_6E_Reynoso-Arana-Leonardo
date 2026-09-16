#pragma once
#include <SFML/Graphics.hpp>
#include "Pokegotchi.hpp"
#include <map>
#include <string>

class DiagramaEstados {
private:
    struct Nodo {
        std::string nombre;
        sf::Vector2f pos;
        bool activo;
    };

    void dibujarLinea(sf::RenderWindow& window, sf::Vector2f inicio, sf::Vector2f fin, sf::Color color);

public:
    void renderizar(sf::RenderWindow& window, const Pokegotchi& pokemon, const sf::Font& font);
};