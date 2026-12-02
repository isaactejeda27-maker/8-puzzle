#include <iostream>
#include <utility> //uso de swap
#include <cstdlib> //uso de rand
#include <ctime> //uso de time
#include "Tablero.h"

using namespace std;

int main() {

    srand(time(0)); //inicializdor de semilla de numeros aleatorios
    Tablero t;
    t.reiniciarTablero();
    t.mezclarTablero(50);
    int fila, columna;
    while(!t.estaResuelto()){
        t.mostrarTablero();
        cout << "Ingrese la fila y columna de la casilla a mover (0-2) o -1 para salir: ";
        cin >> fila >> columna;
        //Validar valor numerico ingresado por el usuario
        if(cin.fail()){
            cin.clear();                 // limpia el error de cin
            cin.ignore(1000, '\n');      // tira lo que el usuario escribió mal
            cout << "Entrada invalida." << endl;
            continue;                    // vuelve al inicio del while
        }
        if(fila == -1 || columna == -1){
            cout << "Saliste del juego." << endl;
            break;
        }
        if(!t.moverCasilla(fila, columna)){
            cout << "Movimiento invalido. Intente nuevamente." << endl;
        }    
    }

    if(t.estaResuelto()){
        cout << "Felicidades!!! Has resuelto el puzzle." << endl;
    }

    return 0;
}