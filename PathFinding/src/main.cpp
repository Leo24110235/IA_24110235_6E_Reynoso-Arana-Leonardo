#include <SFML/Graphics.hpp>
#include "Map.hpp"
#include "Pikachu.hpp"
#include "AStar.hpp"

int main() {
    // Definición del tamaño de la ventana compatible con SFML 3
    sf::Vector2u windowSize(
        static_cast<unsigned int>(Map::COLS * Map::TILE_SIZE), 
        static_cast<unsigned int>(Map::ROWS * Map::TILE_SIZE)
    );

    sf::RenderWindow window(sf::VideoMode(windowSize), "Pokemon Bosque Verde - A* Pathfinding");
    window.setFramerateLimit(60);

    Map map;
    if (!map.load("assets/fondo.png")) return -1;

    Pikachu pikachu;
    if (!pikachu.load()) return -1;

    sf::Clock clock;

    while (window.isOpen()) {
        // Bucle de eventos utilizando std::optional (SFML 3)
        while (const auto event = window.pollEvent()) {
            
            // Evento de cerrar la ventana
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // Evento de clic del ratón
            if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePressed->button == sf::Mouse::Button::Left) {
                    int mouseX = mousePressed->position.x / Map::TILE_SIZE;
                    int mouseY = mousePressed->position.y / Map::TILE_SIZE;

                    sf::Vector2i startPos = pikachu.getGridPosition();
                    sf::Vector2i targetPos(mouseX, mouseY);

                    // Calcular la ruta con A*
                    std::vector<sf::Vector2i> path = AStar::findPath(
                        startPos, targetPos, map.getGrid(), Map::COLS, Map::ROWS
                    );

                    pikachu.setPath(path);
                }
            }
        }

        float deltaTime = clock.restart().asSeconds();
        pikachu.update(deltaTime);

        window.clear();
        map.draw(window);
        pikachu.draw(window);
        window.display();
    }

    return 0;
}