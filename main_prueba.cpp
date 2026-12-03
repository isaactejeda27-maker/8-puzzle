#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Tablero.h"
using namespace std;

int main() {
    srand(time(0));
    Tablero t;
    t.reiniciarTablero();
    t.mezclarTablero(50);

    cout << "Movimientos al iniciar: " << t.obtenerMovimientos() << endl;  // debe dar 0
    t.mostrarTablero();

    // Prueba con las 4 casillas vecinas al hueco: la primera que sea válida cuenta
    int filas[4]    = {0, 1, 1, 2};
    int columnas[4] = {1, 0, 2, 1};
    bool movido = false;
    for (int k = 0; k < 4 && !movido; k++) {
        movido = t.moverCasilla(filas[k], columnas[k]);
    }
    cout << "Movimiento valido hecho: " << movido << endl;                 // debe dar 1
    cout << "Movimientos despues de mover: " << t.obtenerMovimientos() << endl;  // debe dar 1
    t.mostrarTablero();

    // Posicion fuera del tablero: siempre es invalida
    cout << "Mover (-1,0): " << t.moverCasilla(-1, 0) << endl;             // debe dar 0
    cout << "Movimientos despues del invalido: " << t.obtenerMovimientos() << endl;  // debe seguir en 1
    return 0;
}