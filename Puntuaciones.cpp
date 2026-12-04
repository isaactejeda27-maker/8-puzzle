#include <fstream>   // ofstream e ifstream: escribir y leer archivos
#include <ctime>     // time, localtime y strftime para fecha DIA/MES/AÑO
#include <string>
#include <iostream>
#include "Puntuaciones.h"

using namespace std;

// Genera la fecha actual del sistema en formato DIA/MES/AÑO (ej. 03/12/2026)
static string obtenerFechaActual(){
    time_t ahora = time(0);
    tm* tiempoLocal = localtime(&ahora);
    char buffer[11];
    strftime(buffer, sizeof(buffer), "%d/%m/%Y", tiempoLocal); 
    return string(buffer);
}

// Agrega una línea nueva al final del archivo
void Puntuaciones::guardarRegistro(string alias, int puntos){
    ofstream archivo("puntuaciones.txt", ios::app);

    if(!archivo.is_open()){
        return;
    }

    string fecha = obtenerFechaActual();

    archivo << alias << " " << puntos << " " << fecha << endl;
    archivo.close();
}

// Lee el archivo completo y llena el arreglo; devuelve cuántos leyó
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

// Calcula los puntos obtenidos según la cantidad de movimientos y un multiplicador
int Puntuaciones::calcularPuntos(int movimientos, double multiplicador){
    // Base máxima de 1000 puntos; se restan 10 puntos por movimiento,
    // con un piso mínimo de 100 puntos al completar el puzzle.
    if(movimientos < 0) movimientos = 0;
    int base = 1000 - (movimientos * 10);
    if(base < 100){
        base = 100;
    }
    if(multiplicador < 0.1) multiplicador = 1.0;
    return static_cast<int>(base * multiplicador);
}

// Actualiza los puntos y la fecha (DIA/MES/AÑO) si el alias existe;
// si no existe, agrega el registro nuevo
void Puntuaciones::acumularPuntos(string alias, int puntos){
    Registro lista[100];
    int total = cargarRegistros(lista, 100);

    bool encontrado = false;
    string fechaActual = obtenerFechaActual();

    for(int i = 0; i < total; i++){
        if(lista[i].alias == alias){
            lista[i].puntos += puntos; // Acumula los puntos
            lista[i].fecha = fechaActual; //actualiza la fecha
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

// Muestra un reporte de puntuaciones ordenadas de mayor a menor
void Puntuaciones::mostrarReporte(){
    Registro lista[100];
    int total = cargarRegistros(lista, 100);

    cout << "Reporte de puntuaciones: (ALIAS - PUNTOS - FECHA)" << endl;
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