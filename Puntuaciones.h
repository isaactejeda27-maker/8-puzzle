#ifndef PUNTUACIONES_H
#define PUNTUACIONES_H

#include <string>
using namespace std;

// Un registro guarda los datos de una línea del archivo
struct Registro {
    string alias;   // nombre del jugador (sin espacios)
    int puntos;          // puntuación obtenida
    string fecha;   // fecha guardada como texto
};

class Puntuaciones {
public:
    // Agrega una línea nueva al final del archivo
    void guardarRegistro(string alias, int puntos);

    // Lee el archivo completo y llena el arreglo; devuelve cuántos leyó
    int cargarRegistros(Registro lista[], int maximo);

    void acumularPuntos(string alias, int puntos);

    void mostrarReporte();
};

#endif