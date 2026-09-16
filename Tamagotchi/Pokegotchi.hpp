#ifndef POKEGOTCHI_HPP
#define POKEGOTCHI_HPP

#include <string>
#include <vector>

enum class Etapa {
    Huevo,
    Pichu,
    Pikachu,
    Raichu
};

enum class Estado {
    Normal,
    Feliz,
    Enfermo,
    Muerto,
    Dormido
};

struct ResultadoAccion {
    bool exito;
    std::string mensaje;
};

class Pokegotchi {
public:
    std::string nombre;
    float hambre;
    float animo;
    float energia;
    float aseo;
    float salud;

    Etapa etapa;
    Estado estado;
    bool muerto;

    int contadorJuego;
    double tiempoTranscurrido;
    double cooldownCurar;
    float temporizadorDormir; // <-- Temporizador de 2 segundos para la animación de dormir

    Pokegotchi(const std::string& n = "Pikachu");

    ResultadoAccion alimentar();
    ResultadoAccion jugar();
    ResultadoAccion dormir();
    ResultadoAccion limpiar();
    ResultadoAccion entrenar();
    ResultadoAccion curar();
    void reiniciar();

    std::vector<std::string> update(float dt);
};

#endif // POKEGOTCHI_HPP