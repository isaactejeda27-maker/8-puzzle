#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <string>
#include "Nivel.h"
#include "Puntuaciones.h"
#include "ModoJuego.h"
#include "ModoManual.h"
#include "ModoInteligente.h"

using namespace std;

int main(){
    srand(static_cast<unsigned int>(time(0)));

    string alias;
    cout << "Ingresa tu alias (sin espacios o solo se guarda el primer texto antes de un espacio): ";
    cin >> alias;

    Puntuaciones puntuaciones;
    char volverAlMenu = 's';

    do {
        int opcionModo = 0;
        do {
            cout << "\n=== SELECCIONA UN MODO DE JUEGO ===" << endl;
            cout << "1. Manual" << endl;
            cout << "2. Inteligente" << endl;
            cout << "3. Reporte de puntuaciones" << endl;
            cout << "4. Salir" << endl;
            cout << "Opcion: ";

            if(!(cin >> opcionModo)){
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                opcionModo = 0;
                cout << "Entrada invalida. Intenta de nuevo." << endl;
                continue;
            }

            if(opcionModo == 3){
                puntuaciones.mostrarReporte();
                cout << "\nPresiona Enter para regresar al menu de inicio...";
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); //se limpia el buffer de entrada
                cin.get();
            } 

            if(opcionModo == 4){
                cout << "SALIENDO........!" << endl;
                return 0;
            }

            else if(opcionModo != 1 && opcionModo != 2 && opcionModo != 3 && opcionModo != 4){
                cout << "Opcion no valida. Elige 1, 2, 3 o 4." << endl;
            }
        } while(opcionModo != 1 && opcionModo != 2 && opcionModo != 3 && opcionModo != 4);

        int opcionNivel = 0;
        do {
            cout << "\n=== SELECCIONA UN NIVEL ===" << endl;
            cout << "1. Nivel 1 - Estandar (25 mezclas, sin limite, 1.0x)" << endl;
            cout << "2. Nivel 2 - Desafio (60 mezclas, limite 70 mov., 1.5x)" << endl;
            cout << "Nivel: ";

            if(!(cin >> opcionNivel)){
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                opcionNivel = 0;
                cout << "Entrada invalida. Intenta de nuevo." << endl;
                continue;
            }

            if(opcionNivel != 1 && opcionNivel != 2){
                cout << "Opcion no valida. Elige 1 o 2." << endl;
            }
        } while(opcionNivel != 1 && opcionNivel != 2);

        Nivel nivelSeleccionado = (opcionNivel == 1)
            ? Nivel::nivelEstandar()
            : Nivel::nivelDesafio();
        nivelSeleccionado.mostrarReglas();

        ModoJuego* modo = nullptr;
        if(opcionModo == 1){
            modo = new ModoManual(alias, nivelSeleccionado, puntuaciones);
        } else {
            modo = new ModoInteligente(alias, nivelSeleccionado);
        }

        modo->ejecutar();

        delete modo;
        modo = nullptr;

        do {
            cout << "\nDeseas regresar al inicio para otra partida? (s/n): ";
            cin >> volverAlMenu;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } while(volverAlMenu != 's' && volverAlMenu != 'S' && volverAlMenu != 'n' && volverAlMenu != 'N');

    } while(volverAlMenu == 's' || volverAlMenu == 'S');

    return 0;
}