#ifndef MODOMANUAL_H
#define MODOMANUAL_H

#include "ModoJuego.h"
#include "Puntuaciones.h"

//clase derivada de ModoJuego que implementa el modo de juego manual, permitiendo al jugador mover las fichas y recibir sugerencias de movimientos mediante el algoritmo A*

class ModoManual : public ModoJuego {
private:
    Puntuaciones& puntuaciones;

public:
    ModoManual(const std::string& alias, const Nivel& nivel, Puntuaciones& punt) : ModoJuego(alias, nivel), puntuaciones(punt) {} void ejecutar() override;
    std::string obtenerNombreModo() const override;
};

#endif