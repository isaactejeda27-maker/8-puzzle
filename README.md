# 8-puzzle

Juego de consola del 8-puzzle en un tablero de 3 x 3. El objetivo es ordenar las
fichas del 1 al 8; el espacio vacio se representa con una casilla en blanco.

## Modos

- **Manual:** escribe el numero de una ficha junto al espacio vacio para moverla.
  Escribe `0` para volver al menu.
- **Inteligente (A\*):** calcula una solucion optima y muestra el tablero paso a
  paso. Presiona Enter para avanzar o `q` y Enter para detener la reproduccion.
- **Nuevo tablero:** genera una configuracion aleatoria que siempre puede
  resolverse.

El modo inteligente usa la distancia Manhattan como heuristica. Los tableros son
estados de un grafo implicito, la cola de prioridad ordena los estados pendientes
por su costo A\*, y los nodos con referencias a sus padres forman el arbol de
busqueda usado para reconstruir la solucion.

## Compilar

Se requiere un compilador compatible con C++17. Desde esta carpeta, ejecuta:

```text
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o 8-puzzle
```

En Windows, el ejecutable generado se llama `8-puzzle.exe`.

Lee el manual de usuario el PDF
