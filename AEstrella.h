#ifndef AESTRELLA_H
#define AESTRELLA_H

#include <vector>
#include <string>

// Estructura para representar un estado del puzzle, incluyendo las fichas, el costo g, la heurística h y el índice del padre
struct EstadoPuzzle {
    std::vector<int> fichas; // 9 elementos (0 = hueco, 1..8 = fichas)
    int g = 0;               // costo desde el estado inicial
    int h = 0;               // heurística (distancia Manhattan)
    int indicePadre = -1;    // índice en el vector de nodos expandidos

    int f() const {
        return g + h;
    }

    bool operator==(const EstadoPuzzle& otro) const {
        return fichas == otro.fichas;
    }
};

// Clase que implementa el algoritmo A* para resolver el 8-puzzle
class AEstrella {
private:
    static int calcularManhattan(const std::vector<int>& actual, const std::vector<int>& objetivo);
    static std::string serializar(const std::vector<int>& estado);
    static bool esResoluble(const std::vector<int>& inicio, const std::vector<int>& objetivo);

public:
    // Solicita y valida los 9 valores (0..8 sin repetir) para un estado en consola
    static bool leerEstadoConsola(const std::string& etiqueta, std::vector<int>& salida);

    // Resuelve de 'inicio' a 'objetivo' usando A*.
    // Llena 'camino' con cada estado paso a paso (incluyendo inicio y objetivo).
    // 'maxNodos' controla cuántos estados se expanden como máximo (0 = sin límite).
    static bool resolver(
        const std::vector<int>& inicio,
        const std::vector<int>& objetivo,
        std::vector<std::vector<int>>& camino,
        int maxNodos = 100000
    );

    // A partir del estado actual y el objetivo, obtiene la (fila, columna) de la ficha
    // que conviene mover para avanzar en la solución con A*.
    static bool sugerirMovimiento(
        const std::vector<int>& actual,
        const std::vector<int>& objetivo,
        int& filaSugerida,
        int& colSugerida,
        int maxNodos = 50000
    );
};

#endif