#include "Nivel.h"
#include <iostream>

using namespace std;

// Implementación de la clase Nivel, que define las reglas y parámetros de operación de cada nivel del juego
Nivel::Nivel(
    int numeroNivel,
    const string& nombre,
    int movimientosMezcla,
    int limiteMovimientos,
    double multiplicadorPuntos

): numeroNivel(numeroNivel), nombre(nombre), movimientosMezcla(movimientosMezcla), limiteMovimientos(limiteMovimientos), multiplicadorPuntos(multiplicadorPuntos) {}

Nivel Nivel::nivelEstandar() {
    // Nivel 1: mezcla moderada, sin límite de movimientos, multiplicador 1.0x
    return Nivel(1, "Estandar", 25, -1, 1.0);
}

Nivel Nivel::nivelDesafio() {
    // Nivel 2: mezcla profunda, límite de 70 movimientos, multiplicador 1.5x
    return Nivel(2, "Desafio", 60, 70, 1.5);
}

int Nivel::getNumeroNivel() const {
    return numeroNivel;
}

string Nivel::getNombre() const {
    return nombre;
}

int Nivel::getMovimientosMezcla() const {
    return movimientosMezcla;
}

int Nivel::getLimiteMovimientos() const {
    return limiteMovimientos;
}

bool Nivel::tieneLimiteMovimientos() const {
    return limiteMovimientos > 0;
}

double Nivel::getMultiplicadorPuntos() const {
    return multiplicadorPuntos;
}

void Nivel::mostrarReglas() const {
    cout << "\n--- Nivel " << numeroNivel << ": " << nombre << " ---" << endl;
    cout << "Mezcla inicial: " << movimientosMezcla << " movimientos aleatorios." << endl;
    if (tieneLimiteMovimientos()) {
        cout << "Limite de movimientos: " << limiteMovimientos << " movimientos." << endl;
    } else {
        cout << "Limite de movimientos: Sin limite." << endl;
    }
    cout << "Bonificacion de puntaje: " << multiplicadorPuntos << "x" << endl;
}