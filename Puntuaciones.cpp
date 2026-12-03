#include <fstream>   // ofstream e ifstream: escribir y leer archivos
#include <ctime>     // time(0): segundos desde 1970
#include <string>
#include <iostream>
#include "Puntuaciones.h"

using namespace std;

void Puntuaciones::guardarRegistro(string alias, int puntos){
    // Abre el archivo; ios::app significa "agregar al final sin borrar lo anterior"
    // Si el archivo no existe, lo crea
    ofstream archivo("puntuaciones.txt", ios::app);

    // Si no se pudo abrir, salimos para no truenar
    if(!archivo.is_open()){
        return;
    }

    // time(0) da la fecha actual como número; to_string lo vuelve texto
    string fecha = to_string(time(0));

    // Escribe una línea: alias, puntos y fecha separados por espacios
    archivo << alias << " " << puntos << " " << fecha << endl;

    // Cierra el archivo para que se guarde bien
    archivo.close();
}

int Puntuaciones::cargarRegistros(Registro lista[], int maximo){
    // Abre el archivo para lectura
    ifstream archivo("puntuaciones.txt");

    // Si no existe todavía (nadie ha jugado), no hay registros
    if(!archivo.is_open()){
        return 0;
    }

    int cantidad = 0;      // cuántos registros llevamos
    string alias, fecha;
    int puntos;

    // Se repite mientras haya espacio en el arreglo Y se pueda leer
    // una línea completa (alias, puntos, fecha)
    while(cantidad < maximo && archivo >> alias >> puntos >> fecha){
        lista[cantidad].alias = alias;     // guarda cada dato en su campo
        lista[cantidad].puntos = puntos;
        lista[cantidad].fecha = fecha;
        cantidad++;                        // pasa a la siguiente posición
    }

    archivo.close();
    return cantidad;       // le dice al que llamó cuántos se leyeron
}

// Suma puntos a un jugador; si no existe, lo agrega como registro nuevo
void Puntuaciones::acumularPuntos(string alias, int puntos){

    // Carga los registros que ya están en el archivo
    Registro lista[100];
    int total = cargarRegistros(lista, 100);

    bool encontrado = false;   // indica si el alias ya existía

    // Busca el alias en todo el arreglo
    for(int i = 0; i < total; i++){
        if(lista[i].alias == alias){
            lista[i].puntos += puntos;
            lista[i].fecha = to_string(time(0));
            encontrado = true;
            break;
        }
    }

    // Solo después de revisar todo: si no existía y hay espacio, se agrega
    if(!encontrado && total < 100){
        lista[total].alias = alias;
        lista[total].puntos = puntos;
        lista[total].fecha = to_string(time(0));
        total++;
    }

    // Reescribe el archivo completo (sin ios::app, se borra y se escribe de cero)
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

    //muestra los registros en orden de puntuación mayor a menor con metodo de burbuja
    std::cout << "Reporte de puntuaciones:" << endl;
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
        std::cout << lista[i].alias << " " << lista[i].puntos << " " << lista[i].fecha << endl;
    }
    
}