#pragma once
#include "Pokegotchi.hpp"
#include <fstream>
#include <sstream>

class GestorGuardado {
private:
    std::string rutaArchivo;

public:
    GestorGuardado(const std::string& ruta = "pokedex.txt");
    bool guardar(const Pokegotchi& p);
    bool cargar(Pokegotchi& p);
};