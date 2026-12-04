#include <iostream>
#include <utility> //uso de swap
#include <cstdlib> //uso de rand
#include <ctime> //uso de time
#include "Tablero.h"

using namespace std;


// Inicializa el tablero en estado resuelto y coloca el hueco en la posición (2, 2)
void Tablero::reiniciarTablero(){

        movimientos = 0;
        int k = 1;
        for(int i=0; i<3; i++){
            for(int j=0; j<3; j++){
                if(k == 9){
                    casillas[i][j] = 0; // Representa el espacio vacío
                    filaVacia = i;
                    columnaVacia = j;
                } else {
                    casillas[i][j] = k++;
                }
            }
        }
    }

// Muestra el tablero en consola; el hueco se ve como "_"
void Tablero::mostrarTablero(){
        for(int i=0; i<3; i++){
            for(int j=0; j<3; j++){
                if(casillas[i][j] == 0) {
                    cout << "_ ";
                } else {
                    cout << casillas[i][j] << " ";
                }
            }
            cout << endl;
        }
    }

// Intenta mover la casilla en (fila, columna) al espacio vacío; devuelve true si se movió, false si no es adyacente
bool Tablero::moverCasilla(int fila, int columna){
            //que la fila y columna estén dentro de los límites del tablero
            if(fila < 0 || fila > 2 || columna < 0 || columna > 2){
                return false;
            }

            // Verifica si la casilla seleccionada es adyacente al espacio vacío
                if((fila == filaVacia && (columna == columnaVacia - 1 || columna == columnaVacia + 1)) || (columna == columnaVacia && (fila == filaVacia - 1 || fila == filaVacia + 1))){
                    // Intercambia la casilla seleccionada con el espacio vacío
                    swap(casillas[fila][columna], casillas[filaVacia][columnaVacia]);
                    // Actualiza la posición del espacio vacío
                    filaVacia = fila;
                    columnaVacia = columna;
                    movimientos++;
                    return true;
                }
            return false; // Movimiento inválido
        }

// Verifica si el tablero está en estado resuelto (1..8 y 0 al final)
bool Tablero::estaResuelto(){
            
            int k = 1;
            for(int i=0; i<3; i++){
                for(int j=0; j<3; j++){
                    
                    if(k == 9) k = 0; // La última casilla debe ser el espacio vacío (0)
                    if(casillas[i][j] != k) return false;
                    k++;
                }
            }
            return true;
        }

// Mezcla el tablero realizando un número dado de movimientos aleatorios
void Tablero::mezclarTablero(int Nmover){
            for(int i=0; i<Nmover; i++){
                int fila, columna;
                do{
                    fila = rand() % 3;
                    columna = rand() % 3;
                } while(!moverCasilla(fila, columna));
            }
            movimientos = 0; // Reinicia el contador de movimientos después de mezclar

    }

// Devuelve el número de una casilla (0 es el hueco); -1 si está fuera del tablero
int Tablero::obtenerCasilla(int fila, int columna){
            if(fila < 0 || fila > 2 || columna < 0 || columna > 2){
                return -1;
            }
        return casillas[fila][columna];
    }

// Devuelve el número de movimientos realizados desde la última mezcla o reinicio
int Tablero::obtenerMovimientos(){
        return movimientos;
    }