#include "DiagramaEstados.hpp"

void DiagramaEstados::dibujarLinea(sf::RenderWindow& window, sf::Vector2f inicio, sf::Vector2f fin, sf::Color color) {
    sf::Vertex line[] = {
        sf::Vertex{inicio, color},
        sf::Vertex{fin, color}
    };
    window.draw(line, 2, sf::PrimitiveType::Lines);
}

void DiagramaEstados::renderizar(sf::RenderWindow& window, const Pokegotchi& pokemon, const sf::Font& font) {
    sf::RectangleShape panel(sf::Vector2f(300.0f, 600.0f));
    panel.setPosition(sf::Vector2f(900.0f, 0.0f));
    panel.setFillColor(sf::Color(25, 28, 36));
    panel.setOutlineThickness(2.0f);
    panel.setOutlineColor(sf::Color(60, 64, 80));
    window.draw(panel);

    // Adaptado a SFML 3: sf::Text requiere la fuente en el constructor
    sf::Text titulo(font, "DIAGRAMA DE ESTADOS", 15);
    titulo.setFillColor(sf::Color::Cyan);
    titulo.setPosition(sf::Vector2f(920.0f, 15.0f));
    window.draw(titulo);

    bool esHuevo = (pokemon.etapa == Etapa::Huevo);
    bool esNormal = (!esHuevo && pokemon.estado == Estado::Normal && !pokemon.muerto);
    bool esFeliz = (!esHuevo && pokemon.estado == Estado::Feliz && !pokemon.muerto);
    bool esEnfermo = (!esHuevo && pokemon.estado == Estado::Enfermo && !pokemon.muerto);
    bool esMuerto = pokemon.muerto;

    std::map<std::string, Nodo> nodos = {
        {"Huevo",   {"[1] Huevo",   {1050.0f, 70.0f},  esHuevo}},
        {"Normal",  {"[2] Normal",  {1050.0f, 170.0f}, esNormal}},
        {"Feliz",   {"[3] Feliz",   {960.0f,  290.0f}, esFeliz}},
        {"Enfermo", {"[4] Enfermo", {1140.0f, 290.0f}, esEnfermo}},
        {"Muerto",  {"[5] Muerto",  {1050.0f, 420.0f}, esMuerto}}
    };

    sf::Color colLinea(100, 110, 130);
    dibujarLinea(window, nodos["Huevo"].pos, nodos["Normal"].pos, colLinea);
    dibujarLinea(window, nodos["Normal"].pos, nodos["Feliz"].pos, colLinea);
    dibujarLinea(window, nodos["Normal"].pos, nodos["Enfermo"].pos, colLinea);
    dibujarLinea(window, nodos["Feliz"].pos, nodos["Normal"].pos, colLinea);
    dibujarLinea(window, nodos["Enfermo"].pos, nodos["Normal"].pos, colLinea);
    dibujarLinea(window, nodos["Enfermo"].pos, nodos["Muerto"].pos, colLinea);

    for (auto& [key, nodo] : nodos) {
        sf::RectangleShape box(sf::Vector2f(100.0f, 40.0f));
        box.setOrigin(sf::Vector2f(50.0f, 20.0f));
        box.setPosition(nodo.pos);

        if (nodo.activo) {
            box.setFillColor(sf::Color(40, 160, 80));
            box.setOutlineColor(sf::Color(100, 255, 100));
            box.setOutlineThickness(3.0f);
        } else {
            box.setFillColor(sf::Color(45, 50, 65));
            box.setOutlineColor(sf::Color(80, 90, 110));
            box.setOutlineThickness(1.0f);
        }
        window.draw(box);

        sf::Text label(font, nodo.nombre, 12);
        label.setFillColor(nodo.activo ? sf::Color::White : sf::Color(180, 190, 200));
        label.setPosition(nodo.pos - sf::Vector2f(40.0f, 8.0f));
        window.draw(label);
    }

    std::string estadoTexto = "Estado: " + std::string(
        esHuevo ? "Eclosionando" :
        esFeliz ? "Feliz (Jugando)" :
        esEnfermo ? "Enfermo (Hambre)" :
        esMuerto ? "Muerto" : "Normal"
    );

    sf::Text statusInfo(font, estadoTexto, 13);
    statusInfo.setFillColor(sf::Color::Yellow);
    statusInfo.setPosition(sf::Vector2f(915.0f, 520.0f));
    window.draw(statusInfo);
}