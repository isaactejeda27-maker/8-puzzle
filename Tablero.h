#ifndef TABLERO_H
#define TABLERO_H

class Tablero{
    
    private:
        int casillas[3][3];
        int filaVacia;
        int columnaVacia;
        int movimientos;

    public:

        int obtenerCasilla(int fila, int columna);
        
        void reiniciarTablero();

        void mostrarTablero();

        bool moverCasilla(int fila, int columna);

        bool estaResuelto();

        void mezclarTablero(int Nmover);

        int obtenerMovimientos();
};

#endif