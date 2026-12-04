
#include "AEstrella.h"
#include <iostream>
#include <limits>
#include <queue>
#include <unordered_set>
#include <algorithm>
#include <cmath>

using namespace std;

//funcion para leer el estado del puzzle desde la consola, validando que los valores sean correctos y no se repitan
bool AEstrella::leerEstadoConsola(const string& etiqueta, vector<int>& salida){ 
    while(true){
        cout << "\nIngresa los 9 valores del estado " << etiqueta << " (numeros del 0 al 8, donde 0 es el espacio vacio):" << endl;

        vector<int> temp(9);
        bool entradaValida = true;

        for(int i = 0; i < 9; i++){
            if(!(cin >> temp[i])){
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Error: debes ingresar solo numeros enteros. Vuelve a insertar todo el estado " << etiqueta << "." << endl;
                entradaValida = false;
                break;
            }
        }

        if(!entradaValida){
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        bool vistos[9] = {false};
        bool hayRepetido = false;
        bool fueraDeRango = false;

        for(int i = 0; i < 9; i++){
            int val = temp[i];
            if(val < 0 || val > 8){
                fueraDeRango = true;
                break;
            }
            if(vistos[val]){
                hayRepetido = true;
                break;
            }
            vistos[val] = true;
        }

        if(fueraDeRango){
            cout << "Error: los numeros deben estar entre 0 y 8. Vuelve a insertar todo el estado " << etiqueta << "." << endl;
            continue;
        }

        if(hayRepetido){
            cout << "Error: hay uno o mas numeros repetidos. Vuelve a insertar todo el estado " << etiqueta << "." << endl;
            continue;
        }

        salida = temp;
        return true;
    }
}

//funcion para calcular la distancia Manhattan entre el estado actual y el objetivo
int AEstrella::calcularManhattan(const vector<int>& actual, const vector<int>& objetivo){
    
    int distancia = 0;
    for(int i = 0; i < 9; i++){
        int valor = actual[i];
        if(valor == 0) continue;

        int posObj = 0;
        for(int j = 0; j < 9; j++){
            if(objetivo[j] == valor){
                posObj = j;
                break;
            }
        }

        int filaActual = i / 3;
        int colActual = i % 3;
        int filaObj = posObj / 3;
        int colObj = posObj % 3;

        distancia += abs(filaActual - filaObj) + abs(colActual - colObj);
    }
    return distancia;
}

//funcion para serializar un estado del puzzle en una cadena de caracteres, para usarlo en el conjunto de cerrados
string AEstrella::serializar(const vector<int>& estado){
    string clave;
    clave.reserve(9);
    for(int v : estado){
        clave.push_back(static_cast<char>('0' + v));
    }
    return clave;
}

//funcion para determinar si un estado del puzzle es resoluble desde otro estado, usando el conteo de inversiones
bool AEstrella::esResoluble(const vector<int>& inicio, const vector<int>& objetivo){
    
    int posEnObjetivo[9] = {0};
    for(int i = 0; i < 9; i++){
        posEnObjetivo[objetivo[i]] = i;
    }

    vector<int> mapeado;
    mapeado.reserve(8);
    for(int v : inicio){
        if(v != 0){
            mapeado.push_back(posEnObjetivo[v]);
        }
    }

    int inversiones = 0;
    for(size_t i = 0; i < mapeado.size(); i++){
        for(size_t j = i + 1; j < mapeado.size(); j++){
            if(mapeado[i] > mapeado[j]){
                inversiones++;
            }
        }
    }

    return (inversiones % 2 == 0);
}

// Estructura para almacenar nodos en la cola de prioridad, con f, h y el índice en la arenas
struct NodoCola {
    int f;
    int h;
    int indiceArena;

    bool operator>(const NodoCola& otro) const {
        if(f != otro.f) return f > otro.f;
        return h > otro.h;
    }
};

// Implementación del algoritmo A* para resolver el 8-puzzle
bool AEstrella::resolver(
    const vector<int>& inicio,
    const vector<int>& objetivo,
    vector<vector<int>>& camino,
    int maxNodos){

    camino.clear();

    if(inicio == objetivo){
        camino.push_back(inicio);
        return true;
    }

    if(!esResoluble(inicio, objetivo)){
        return false;
    }

    vector<EstadoPuzzle> arena; //vector que almacena todos los estados expandidos
    priority_queue<NodoCola, vector<NodoCola>, greater<NodoCola>> abierta; //cola de prioridad que almacena los estados abiertos, ordenados por f y h
    unordered_set<string> cerrados; //conjunto que almacena los estados cerrados, para evitar expandirlos nuevamente

    EstadoPuzzle raiz;
    raiz.fichas = inicio;
    raiz.g = 0;
    raiz.h = calcularManhattan(inicio, objetivo);
    raiz.indicePadre = -1;

    arena.push_back(raiz); 
    abierta.push({raiz.f(), raiz.h, 0});

    const int dFila[4] = {-1, 1, 0, 0};
    const int dCol[4]  = {0, 0, -1, 1};

    int expandidos = 0;

    while(!abierta.empty()){
        if(maxNodos > 0 && expandidos >= maxNodos){
            return false;
        }

        NodoCola actualCola = abierta.top(); 
        abierta.pop();

        int idxActual = actualCola.indiceArena;
        EstadoPuzzle actual = arena[idxActual];

        string claveActual = serializar(actual.fichas);
        if(cerrados.count(claveActual)){
            continue;
        }
        cerrados.insert(claveActual);
        expandidos++;

        if(actual.fichas == objetivo){
            vector<vector<int>> reversa;
            int cursor = idxActual;
            while(cursor != -1){
                reversa.push_back(arena[cursor].fichas);
                cursor = arena[cursor].indicePadre;
            }
            reverse(reversa.begin(), reversa.end());
            camino = move(reversa);
            return true;
        }

        int posVacia = 0;
        for(int i = 0; i < 9; i++){
            if(actual.fichas[i] == 0){
                posVacia = i;
                break;
            }
        }

        int filaVacia = posVacia / 3;
        int colVacia = posVacia % 3;

        for(int dir = 0; dir < 4; dir++){
            int nuevaFila = filaVacia + dFila[dir];
            int nuevaCol  = colVacia + dCol[dir];

            if(nuevaFila < 0 || nuevaFila > 2 || nuevaCol < 0 || nuevaCol > 2){
                continue;
            }

            vector<int> siguienteFichas = actual.fichas;
            int nuevaPos = nuevaFila * 3 + nuevaCol;
            swap(siguienteFichas[posVacia], siguienteFichas[nuevaPos]);

            string claveSig = serializar(siguienteFichas);
            if(cerrados.count(claveSig)){
                continue;
            }

            EstadoPuzzle hijo;
            hijo.fichas = move(siguienteFichas);
            hijo.g = actual.g + 1;
            hijo.h = calcularManhattan(hijo.fichas, objetivo);
            hijo.indicePadre = idxActual;

            int idxHijo = static_cast<int>(arena.size());
            arena.push_back(move(hijo));
            abierta.push({arena[idxHijo].f(), arena[idxHijo].h, idxHijo});
        }
    }

    return false;
}

bool AEstrella::sugerirMovimiento(
    const vector<int>& actual,
    const vector<int>& objetivo,
    int& filaSugerida,
    int& colSugerida,
    int maxNodos
){
    vector<vector<int>> camino;
    if(!resolver(actual, objetivo, camino, maxNodos) || camino.size() < 2){
        return false;
    }

    const vector<int>& siguiente = camino[1];

    // La ficha que el jugador debe pulsar es la que en 'actual' NO era 0
    // y en 'siguiente' pasó a ser 0 (porque se movió al espacio vacío).
    for(int i = 0; i < 9; i++){
        if(actual[i] != 0 && siguiente[i] == 0){
            filaSugerida = i / 3;
            colSugerida  = i % 3;
            return true;
        }
    }

    return false;
}