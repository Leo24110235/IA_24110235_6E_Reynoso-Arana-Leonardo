#include "GestorGuardado.hpp"

GestorGuardado::GestorGuardado(const std::string& ruta) : rutaArchivo(ruta) {}

bool GestorGuardado::guardar(const Pokegotchi& p) {
    std::ofstream out(rutaArchivo, std::ios::trunc);
    if (!out.is_open()) return false;
    out << "nombre=" << p.nombre << "\n"
        << "hambre=" << p.hambre << "\n"
        << "animo=" << p.animo << "\n"
        << "energia=" << p.energia << "\n"
        << "aseo=" << p.aseo << "\n"
        << "salud=" << p.salud << "\n"
        << "etapa=" << (int)p.etapa << "\n"
        << "estado=" << (int)p.estado << "\n"
        << "muerto=" << (p.muerto ? 1 : 0) << "\n"
        << "contadorJuego=" << p.contadorJuego << "\n"
        << "tiempoTranscurrido=" << p.tiempoTranscurrido << "\n"
        << "cooldownCurar=" << p.cooldownCurar << "\n";
    return true;
}

bool GestorGuardado::cargar(Pokegotchi& p) {
    std::ifstream in(rutaArchivo);
    if (!in.is_open()) return false;
    std::string linea;
    while (std::getline(in, linea)) {
        auto pos = linea.find('=');
        if (pos == std::string::npos) continue;
        std::string k = linea.substr(0, pos), v = linea.substr(pos + 1);
        std::istringstream iss(v);
        if (k == "nombre") p.nombre = v;
        else if (k == "hambre") iss >> p.hambre;
        else if (k == "animo") iss >> p.animo;
        else if (k == "energia") iss >> p.energia;
        else if (k == "aseo") iss >> p.aseo;
        else if (k == "salud") iss >> p.salud;
        else if (k == "etapa") { int e; iss >> e; p.etapa = (Etapa)e; }
        else if (k == "estado") { int es; iss >> es; p.estado = (Estado)es; }
        else if (k == "muerto") { int m; iss >> m; p.muerto = (m != 0); }
        else if (k == "contadorJuego") iss >> p.contadorJuego;
        else if (k == "tiempoTranscurrido") iss >> p.tiempoTranscurrido;
        else if (k == "cooldownCurar") iss >> p.cooldownCurar;
    }
    return true;
}