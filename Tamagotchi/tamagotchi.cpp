#include <SFML/Graphics.hpp>
#include "Pokegotchi.hpp"
#include "DiagramaEstados.hpp"
#include <iostream>
#include <algorithm>

std::string obtenerRutaImagen(Etapa etapa, Estado estado) {
    if (etapa == Etapa::Huevo) return "img/Huevo.png";

    std::string prefijo;
    switch (etapa) {
        case Etapa::Pichu:   prefijo = "img/pichu_"; break;
        case Etapa::Pikachu: prefijo = "img/pikachu_"; break;
        case Etapa::Raichu:  prefijo = "img/raychu_"; break;
        default: break;
    }

    switch (estado) {
        case Estado::Normal:  return prefijo + "normal.png";
        case Estado::Feliz:   return prefijo + "feliz.png";
        case Estado::Enfermo: return prefijo + "enfermo.png";
        case Estado::Muerto:  return prefijo + "muerto.png";
        case Estado::Dormido: return prefijo + "dormido.png";
    }
    return "img/Huevo.png";
}

void dibujarBarraEstado(sf::RenderWindow& window, const sf::Font& font, float x, float y, 
                       const std::string& etiqueta, float valor, sf::Color color) {
    sf::Text texto(font);
    texto.setString(etiqueta + ": " + std::to_string(static_cast<int>(valor)) + "%");
    texto.setCharacterSize(12);
    texto.setFillColor(sf::Color::White);
    texto.setPosition({x, y});
    window.draw(texto);

    sf::RectangleShape fondoBarra({150.0f, 10.0f});
    fondoBarra.setPosition({x, y + 16.0f});
    fondoBarra.setFillColor(sf::Color(30, 30, 30, 220));
    fondoBarra.setOutlineThickness(1.0f);
    fondoBarra.setOutlineColor(sf::Color(150, 150, 150));
    window.draw(fondoBarra);

    float porcentaje = std::clamp(valor / 100.0f, 0.0f, 1.0f);
    sf::RectangleShape rellenoBarra({150.0f * porcentaje, 10.0f});
    rellenoBarra.setPosition({x, y + 16.0f});
    rellenoBarra.setFillColor(color);
    window.draw(rellenoBarra);
}

int main() {
    sf::RenderWindow window(sf::VideoMode({1200u, 600u}), "Pokegotchi");
    window.setFramerateLimit(60);

    Pokegotchi pokemon("Pikachu");
    DiagramaEstados diagrama;

    sf::Font font;
    if (!font.openFromFile("docs/arial.ttf") &&
        !font.openFromFile("arial.ttf") &&
        !font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cerr << "Error al cargar la fuente." << std::endl;
    }

    // Carga de texturas
    sf::Texture texFondo, texAlimentar, texCurar, texEntrenar, texJugar, texLimpiar, texDormir;
    (void)texFondo.loadFromFile("img/fondo.png");
    (void)texAlimentar.loadFromFile("img/btn_alimentar.png");
    (void)texCurar.loadFromFile("img/btn_curar.png");
    (void)texEntrenar.loadFromFile("img/btn_entrenar.png");
    (void)texJugar.loadFromFile("img/btn_jugar.png");
    (void)texLimpiar.loadFromFile("img/btn_limpiar.png");
    
    bool hayBtnDormir = texDormir.loadFromFile("img/btn_dormir.jpg");

    // Inicialización de Sprites
    sf::Sprite sprFondo(texFondo);
    sf::Sprite sprAlimentar(texAlimentar);
    sf::Sprite sprCurar(texCurar);
    sf::Sprite sprEntrenar(texEntrenar);
    sf::Sprite sprJugar(texJugar);
    sf::Sprite sprLimpiar(texLimpiar);
    sf::Sprite sprDormir(texDormir);

    // Ajuste automático de tamaño uniforme a 52x52 píxeles para todos los botones
    float tamBoton = 52.0f;
    auto autoEscala = [tamBoton](sf::Sprite& sprite, const sf::Texture& tex) {
        sf::Vector2u size = tex.getSize();
        if (size.x > 0 && size.y > 0) {
            sprite.setScale({tamBoton / static_cast<float>(size.x), tamBoton / static_cast<float>(size.y)});
        }
    };

    autoEscala(sprAlimentar, texAlimentar);
    autoEscala(sprCurar, texCurar);
    autoEscala(sprEntrenar, texEntrenar);
    autoEscala(sprJugar, texJugar);
    autoEscala(sprLimpiar, texLimpiar);

    // Botón de respaldo en caso de fallo de imagen
    sf::RectangleShape btnDormirFallback({tamBoton, tamBoton});
    btnDormirFallback.setFillColor(sf::Color(40, 60, 140));
    btnDormirFallback.setOutlineThickness(2.0f);
    btnDormirFallback.setOutlineColor(sf::Color::White);

    sf::Text txtDormir(font);
    txtDormir.setString("Zzz");
    txtDormir.setCharacterSize(16);
    txtDormir.setFillColor(sf::Color::Yellow);

    if (hayBtnDormir) {
        autoEscala(sprDormir, texDormir);
    }

    // Posicionamiento alineado
    float startX = 15.0f;
    float pasoX = 62.0f;
    float posY = 450.0f;

    sprAlimentar.setPosition({startX + 0 * pasoX, posY});
    sprCurar.setPosition({startX + 1 * pasoX, posY});
    sprEntrenar.setPosition({startX + 2 * pasoX, posY});
    sprJugar.setPosition({startX + 3 * pasoX, posY});
    sprLimpiar.setPosition({startX + 4 * pasoX, posY});

    sf::Vector2f posDormir{startX + 5 * pasoX, posY};
    sprDormir.setPosition(posDormir);
    btnDormirFallback.setPosition(posDormir);
    txtDormir.setPosition({posDormir.x + 10.0f, posDormir.y + 14.0f});

    sf::Texture texPokemon;
    sf::Sprite sprPokemon(texPokemon);
    sprPokemon.setPosition({250.0f, 180.0f});

    sf::Clock clock;
    std::string rutaImagenActual = "";

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePressed->button == sf::Mouse::Button::Left) {
                    sf::Vector2f mousePos(static_cast<float>(mousePressed->position.x), static_cast<float>(mousePressed->position.y));

                    if (pokemon.etapa != Etapa::Huevo && !pokemon.muerto) {
                        if (sprAlimentar.getGlobalBounds().contains(mousePos)) {
                            pokemon.alimentar();
                        }
                        else if (sprCurar.getGlobalBounds().contains(mousePos)) {
                            pokemon.curar();
                            // Restaura salud un 25% extra al usar el remedio
                            pokemon.salud = std::min(100.0f, pokemon.salud + 25.0f);
                        }
                        else if (sprEntrenar.getGlobalBounds().contains(mousePos)) {
                            pokemon.entrenar();
                        }
                        else if (sprJugar.getGlobalBounds().contains(mousePos)) {
                            pokemon.jugar();
                        }
                        else if (sprLimpiar.getGlobalBounds().contains(mousePos)) {
                            pokemon.limpiar();
                        }
                        else {
                            sf::FloatRect boundsDormir = hayBtnDormir ? sprDormir.getGlobalBounds() : btnDormirFallback.getGlobalBounds();
                            if (boundsDormir.contains(mousePos)) {
                                pokemon.dormir();
                            }
                        }
                    }
                }
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::R) {
                    if (pokemon.muerto) pokemon.reiniciar();
                }
            }
        }

        pokemon.update(dt * 7.5f);

        std::string nuevaRuta = obtenerRutaImagen(pokemon.etapa, pokemon.estado);
        if (nuevaRuta != rutaImagenActual) {
            if (texPokemon.loadFromFile(nuevaRuta)) {
                sprPokemon.setTexture(texPokemon, true);
                rutaImagenActual = nuevaRuta;
            }
        }

        window.clear();
        window.draw(sprFondo);
        window.draw(sprPokemon);

        if (pokemon.etapa != Etapa::Huevo) {
            window.draw(sprAlimentar);
            window.draw(sprCurar);
            window.draw(sprEntrenar);
            window.draw(sprJugar);
            window.draw(sprLimpiar);

            if (hayBtnDormir) {
                window.draw(sprDormir);
            } else {
                window.draw(btnDormirFallback);
                window.draw(txtDormir);
            }
        }

        diagrama.renderizar(window, pokemon, font);

        if (pokemon.etapa != Etapa::Huevo) {
            sf::RectangleShape panelHUD({175.0f, 210.0f});
            panelHUD.setPosition({480.0f, 15.0f});
            panelHUD.setFillColor(sf::Color(20, 25, 35, 220));
            panelHUD.setOutlineThickness(2.0f);
            panelHUD.setOutlineColor(sf::Color(80, 100, 140));
            window.draw(panelHUD);

            float hudX = 490.0f;
            dibujarBarraEstado(window, font, hudX, 25.0f,  "Salud", pokemon.salud, sf::Color::Red);
            dibujarBarraEstado(window, font, hudX, 60.0f,  "Hambre", pokemon.hambre, sf::Color(240, 150, 20));
            dibujarBarraEstado(window, font, hudX, 95.0f,  "Energia", pokemon.energia, sf::Color::Yellow);
            dibujarBarraEstado(window, font, hudX, 130.0f, "Animo", pokemon.animo, sf::Color::Cyan);
            dibujarBarraEstado(window, font, hudX, 165.0f, "Aseo", pokemon.aseo, sf::Color::Green);
        }

        window.display();
    }

    return 0;
}   