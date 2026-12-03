#include <iostream>
#include "Puntuaciones.h"
using namespace std;

int main(){
    Puntuaciones p;

    p.acumularPuntos("Isaac", 20);
    p.acumularPuntos("Isaac", 40);
    p.acumularPuntos("Ana", 50);

    p.mostrarReporte();
    return 0;
}