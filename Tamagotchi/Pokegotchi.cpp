#include "Pokegotchi.hpp"
#include <algorithm>

Pokegotchi::Pokegotchi(const std::string& n)
    : nombre(n), hambre(80.0f), animo(80.0f), energia(80.0f), aseo(80.0f), salud(100.0f),
      etapa(Etapa::Huevo), estado(Estado::Normal), muerto(false),
      contadorJuego(0), tiempoTranscurrido(0.0), cooldownCurar(0.0), temporizadorDormir(0.0f) {}

ResultadoAccion Pokegotchi::alimentar() {
    if (muerto || etapa == Etapa::Huevo) return { false, "No puedes alimentar ahora." };
    hambre = std::min(100.0f, hambre + 25.0f);
    animo = std::min(100.0f, animo + 5.0f);
    if (salud > 20.0f && estado == Estado::Enfermo) estado = Estado::Normal;
    return { true, nombre + " comio gustosamente." };
}

ResultadoAccion Pokegotchi::jugar() {
    if (muerto || etapa == Etapa::Huevo) return { false, "No puedes jugar ahora." };
    if (energia < 15.0f) return { false, nombre + " esta muy cansado para jugar." };

    animo = std::min(100.0f, animo + 25.0f);
    energia = std::max(0.0f, energia - 15.0f);
    hambre = std::max(0.0f, hambre - 10.0f);
    contadorJuego++;

    if (estado != Estado::Enfermo) estado = Estado::Feliz;
    return { true, "¡Jugaste con " + nombre + "!" };
}

ResultadoAccion Pokegotchi::dormir() {
    if (muerto || etapa == Etapa::Huevo) return { false, "No se puede dormir ahora." };
    
    // Activa la animación/imagen de dormir por 2 segundos
    estado = Estado::Dormido;
    temporizadorDormir = 2.0f;
    
    return { true, nombre + " se durmio para recuperar energia." };
}

ResultadoAccion Pokegotchi::limpiar() {
    if (muerto || etapa == Etapa::Huevo) return { false, "No se puede limpiar." };
    aseo = 100.0f;
    return { true, "¡Area y Pokemon limpios!" };
}

ResultadoAccion Pokegotchi::entrenar() {
    if (muerto || etapa == Etapa::Huevo) return { false, "No puedes entrenar." };

    // Evolución si la Energía está por encima del 90%
    if (energia > 90.0f) {
        if (etapa == Etapa::Pichu) {
            etapa = Etapa::Pikachu;
            energia = 50.0f; // Restablece energía tras evolucionar
            estado = Estado::Normal;
            return { true, "¡Energia al maximo! ¡Pichu evoluciono a Pikachu!" };
        } else if (etapa == Etapa::Pikachu) {
            etapa = Etapa::Raichu;
            energia = 50.0f;
            estado = Estado::Normal;
            return { true, "¡Energia al maximo! ¡Pikachu evoluciono a Raichu!" };
        }
    }

    if (energia < 25.0f) return { false, "Demasiado cansado para entrenar." };

    energia = std::max(0.0f, energia - 25.0f);
    hambre = std::max(0.0f, hambre - 15.0f);
    animo = std::min(100.0f, animo + 15.0f);

    return { true, "¡Gran sesion de entrenamiento!" };
}

ResultadoAccion Pokegotchi::curar() {
    if (muerto || etapa == Etapa::Huevo) return { false, "No se puede curar." };
    if (cooldownCurar > 0) return { false, "Cura en enfriamiento (" + std::to_string((int)cooldownCurar) + "s)." };

    salud = 100.0f;
    estado = Estado::Normal;
    cooldownCurar = 60.0;
    return { true, "¡Pokemon curado con exito!" };
}

void Pokegotchi::reiniciar() {
    *this = Pokegotchi("Pikachu");
}

std::vector<std::string> Pokegotchi::update(float dt) {
    std::vector<std::string> msgs;
    if (muerto) return msgs;

    tiempoTranscurrido += dt;
    if (cooldownCurar > 0) cooldownCurar = std::max(0.0, cooldownCurar - static_cast<double>(dt));

    if (etapa == Etapa::Huevo) {
        if (tiempoTranscurrido >= 5.0) {
            etapa = Etapa::Pichu;
            estado = Estado::Normal;
            msgs.push_back("¡El huevo ha eclosionado! Nacio Pichu.");
        }
        return msgs;
    }

    // Control del temporizador de 2 segundos para dormir y recuperar energía
    if (temporizadorDormir > 0.0f) {
        temporizadorDormir -= dt;
        estado = Estado::Dormido;
        
        // Recupera energía rápidamente durante la siesta hasta llegar al 100%
        energia = std::min(100.0f, energia + dt * 35.0f);

        if (temporizadorDormir <= 0.0f) {
            temporizadorDormir = 0.0f;
            if (salud > 0.0f && hambre > 0.0f) {
                estado = Estado::Normal; // Vuelve al estado normal al despertar
            }
        }
    } else {
        energia = std::max(0.0f, energia - dt * 0.08f);
    }

    hambre = std::max(0.0f, hambre - dt * 0.15f);
    animo = std::max(0.0f, animo - dt * 0.10f);
    aseo = std::max(0.0f, aseo - dt * 0.05f);

    if (hambre <= 0.0f) {
        salud = std::max(0.0f, salud - dt * 0.5f);
        estado = Estado::Enfermo;
    }

    if (salud <= 0.0f) {
        muerto = true;
        estado = Estado::Muerto;
        msgs.push_back("Fin del Juego: " + nombre + " ha fallecido.");
    }

    return msgs;
}