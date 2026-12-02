#include <iostream>
#include <utility> //uso de swap
#include <cstdlib> //uso de rand
#include <ctime> //uso de time

using namespace std;

class Tablero{
    
    private:
        int casillas[3][3];
        int filaVacia;
        int columnaVacia;

    public:
        void reiniciarTablero(){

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
        void mostrarTablero(){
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

        bool moverCasilla(int fila, int columna){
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
                    return true;
                }
            return false; // Movimiento inválido
        }

        bool estaResuelto(){
            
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
        void mezclarTablero(int movimientos){
            for(int i=0; i<movimientos; i++){
                int fila, columna;
                do{
                    fila = rand() % 3;
                    columna = rand() % 3;
                } while(!moverCasilla(fila, columna));
            }
        }
        
};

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
        cout << "¡Felicidades! Has resuelto el puzzle." << endl;
    }
    
    return 0;
}