#ifndef PUNTUACIONES_H
#define PUNTUACIONES_H

#include <string>
using namespace std;

// Un registro guarda los datos de una línea del archivo
struct Registro {
    string alias;   // nombre del jugador (sin espacios)
    int puntos;     // puntuación obtenida
    string fecha;   // fecha guardada como texto
};

class Puntuaciones {
public:
    // Agrega una línea nueva al final del archivo
    void guardarRegistro(string alias, int puntos);

    // Lee el archivo completo y llena el arreglo; devuelve cuántos leyó
    int cargarRegistros(Registro lista[], int maximo);

    // Si el alias existe, actualiza sus puntos con el nuevo puntaje (sin sumar anteriores);
    // si no existe, lo agrega como registro nuevo
    void acumularPuntos(string alias, int puntos);

    // Calcula los puntos obtenidos según la cantidad de movimientos y un multiplicador
    int calcularPuntos(int movimientos, double multiplicador = 1.0);

    void mostrarReporte();
};

#endif