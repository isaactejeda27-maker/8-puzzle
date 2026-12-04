#ifndef MODOJUEGO_H
#define MODOJUEGO_H

#include <string>
#include "Nivel.h"

// Clase base abstracta que define la interfaz común de los modos de juego
class ModoJuego {
protected:
    std::string aliasJugador;
    Nivel nivelActual;

public:
    ModoJuego(const std::string& alias, const Nivel& nivel) : aliasJugador(alias), nivelActual(nivel) {} virtual ~ModoJuego() = default; // Destructor virtual para permitir la destrucción adecuada de objetos derivados

    // Método polimórfico que cada modo implementa según sus reglas
    virtual void ejecutar() = 0;

    // Método virtual que permite identificar el nombre del modo
    virtual std::string obtenerNombreModo() const = 0;
};

#endif