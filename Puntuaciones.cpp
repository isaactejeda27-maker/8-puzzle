#include <fstream>   // ofstream e ifstream: escribir y leer archivos
#include <ctime>     // time(0): segundos desde 1970
#include <string>
#include <iostream>
#include "Puntuaciones.h"

using namespace std;

void Puntuaciones::guardarRegistro(string alias, int puntos){
    ofstream archivo("puntuaciones.txt", ios::app);

    if(!archivo.is_open()){
        return;
    }

    // La fecha se actualiza/genera sola automáticamente
    string fecha = to_string(time(0));

    archivo << alias << " " << puntos << " " << fecha << endl;
    archivo.close();
}

int Puntuaciones::cargarRegistros(Registro lista[], int maximo){
    ifstream archivo("puntuaciones.txt");

    if(!archivo.is_open()){
        return 0;
    }

    int cantidad = 0;
    string alias, fecha;
    int puntos;

    while(cantidad < maximo && archivo >> alias >> puntos >> fecha){
        lista[cantidad].alias = alias;
        lista[cantidad].puntos = puntos;
        lista[cantidad].fecha = fecha;
        cantidad++;
    }

    archivo.close();
    return cantidad;
}

int Puntuaciones::calcularPuntos(int movimientos){
    // Base máxima de 1000 puntos; se restan 10 puntos por movimiento,
    // con un piso mínimo de 100 puntos al completar el puzzle.
    if(movimientos < 0) movimientos = 0;
    int puntos = 1000 - (movimientos * 10);
    if(puntos < 100){
        puntos = 100;
    }
    return puntos;
}

// Actualiza los puntos al nuevo valor si existe (sin sumar los anteriores);
// si no existe, agrega el registro nuevo
void Puntuaciones::acumularPuntos(string alias, int puntos){
    Registro lista[100];
    int total = cargarRegistros(lista, 100);

    bool encontrado = false;
    string fechaActual = to_string(time(0));

    for(int i = 0; i < total; i++){
        if(lista[i].alias == alias){
            lista[i].puntos = puntos;     // reemplaza por el nuevo puntaje
            lista[i].fecha = fechaActual;  // actualiza fecha automáticamente
            encontrado = true;
            break;
        }
    }

    if(!encontrado && total < 100){
        lista[total].alias = alias;
        lista[total].puntos = puntos;
        lista[total].fecha = fechaActual;
        total++;
    }

    ofstream archivo("puntuaciones.txt");
    if(!archivo.is_open()){
        cerr << "Error: no se pudo abrir el archivo para escribir." << endl;
        return;
    }

    for(int i = 0; i < total; i++){
        archivo << lista[i].alias << " " << lista[i].puntos << " " << lista[i].fecha << endl;
    }

    archivo.close();
}

void Puntuaciones::mostrarReporte(){
    Registro lista[100];
    int total = cargarRegistros(lista, 100);

    cout << "Reporte de puntuaciones:" << endl;
    for(int i = 0; i < total - 1; i++){
        for(int j = 0; j < total - i - 1; j++){
            if(lista[j].puntos < lista[j + 1].puntos){
                Registro temp = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = temp;
            }
        }
    }

    for(int i = 0; i < total; i++){
        cout << lista[i].alias << " " << lista[i].puntos << " " << lista[i].fecha << endl;
    }
}