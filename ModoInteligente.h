#ifndef MODOINTELIGENTE_H
#define MODOINTELIGENTE_H

#include "ModoJuego.h"

// Clase derivada que implementa el modo de juego inteligente utilizando el algoritmo A*
class ModoInteligente : public ModoJuego {
public:
    ModoInteligente(const std::string& alias, const Nivel& nivel)
        : ModoJuego(alias, nivel) {}

    void ejecutar() override;
    std::string obtenerNombreModo() const override;
};

#endif