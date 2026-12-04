#ifndef NIVEL_H
#define NIVEL_H

#include <string>

// Define las reglas y parámetros de operación de cada nivel del juego
class Nivel {
private:
    int numeroNivel;
    std::string nombre;
    int movimientosMezcla;
    int limiteMovimientos;     // -1 indica que no hay límite de movimientos
    double multiplicadorPuntos;

public:
    Nivel(
        int numeroNivel,
        const std::string& nombre,
        int movimientosMezcla,
        int limiteMovimientos,
        double multiplicadorPuntos
    );

    // Fábricas predefinidas para los dos niveles del proyecto
    static Nivel nivelEstandar();
    static Nivel nivelDesafio();

    int getNumeroNivel() const;
    std::string getNombre() const;
    int getMovimientosMezcla() const;
    int getLimiteMovimientos() const;
    bool tieneLimiteMovimientos() const;
    double getMultiplicadorPuntos() const;

    // Imprime en consola el alcance y reglas del nivel seleccionado
    void mostrarReglas() const;
};

#endif