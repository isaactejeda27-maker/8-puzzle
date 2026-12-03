#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <string>
#include "Tablero.h"
#include "Puntuaciones.h"

using namespace std;

const int TAM_CASILLA = 120;              // tamaño de cada cuadro en píxeles
const int TAM_VENTANA = TAM_CASILLA * 3;  // la ventana es de 3x3 cuadros

// Dibuja todo el tablero según lo que guarda la clase Tablero
void dibujarTablero(Tablero& t, ALLEGRO_FONT* fuente){
    al_clear_to_color(al_map_rgb(30, 30, 30)); // fondo gris oscuro

    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            int valor = t.obtenerCasilla(i, j);
            if(valor == 0) continue;           // el hueco no se dibuja

            float x = j * TAM_CASILLA;
            float y = i * TAM_CASILLA;

            al_draw_filled_rectangle(x + 4, y + 4, x + TAM_CASILLA - 4, y + TAM_CASILLA - 4, al_map_rgb(70, 130, 200));

            ALLEGRO_TRANSFORM transformacion;
            al_identity_transform(&transformacion);
            al_scale_transform(&transformacion, 4, 4);
            al_translate_transform(&transformacion, x + TAM_CASILLA / 2, y + TAM_CASILLA / 2);
            al_use_transform(&transformacion);

            al_draw_textf(fuente, al_map_rgb(255, 255, 255), 0, -al_get_font_line_height(fuente) / 2.0, ALLEGRO_ALIGN_CENTER, "%d", valor);

            al_identity_transform(&transformacion);
            al_use_transform(&transformacion);
        }
    }
    al_flip_display();
}

// Modo manual actual en ventana Allegro
void jugarModoManual(const string& alias, Puntuaciones& puntuaciones){
    if(!al_init() || !al_init_primitives_addon() || !al_init_font_addon() || !al_install_mouse()){
        cerr << "Error al inicializar Allegro." << endl;
        return;
    }

    ALLEGRO_DISPLAY* ventana = al_create_display(TAM_VENTANA, TAM_VENTANA);
    if(!ventana){
        cerr << "Error al crear la ventana." << endl;
        return;
    }
    al_set_window_title(ventana, ("8-puzzle (Manual) - Jugador: " + alias).c_str());

    ALLEGRO_FONT* fuente = al_create_builtin_font();
    ALLEGRO_EVENT_QUEUE* cola = al_create_event_queue();
    al_register_event_source(cola, al_get_display_event_source(ventana));
    al_register_event_source(cola, al_get_mouse_event_source());

    Tablero t;
    t.reiniciarTablero();
    t.mezclarTablero(50);
    dibujarTablero(t, fuente);

    bool resueltoGuardado = false;
    bool salir = false;

    while(!salir){
        ALLEGRO_EVENT evento;
        al_wait_for_event(cola, &evento);

        if(evento.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            salir = true;
        }
        else if(evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && !resueltoGuardado){
            int columna = evento.mouse.x / TAM_CASILLA;
            int fila = evento.mouse.y / TAM_CASILLA;

            t.moverCasilla(fila, columna);
            dibujarTablero(t, fuente);

            if(t.estaResuelto()){
                resueltoGuardado = true;
                int movimientos = t.obtenerMovimientos();
                int puntosObtenidos = puntuaciones.calcularPuntos(movimientos);

                puntuaciones.acumularPuntos(alias, puntosObtenidos);

                al_set_window_title(ventana, "8-puzzle - Resuelto!");
                cout << "\n¡Puzzle resuelto!" << endl;
                cout << "Jugador: " << alias << endl;
                cout << "Movimientos: " << movimientos << endl;
                cout << "Puntos asignados: " << puntosObtenidos << endl;
                cout << endl;
                puntuaciones.mostrarReporte();
            }
        }
    }

    al_destroy_event_queue(cola);
    al_destroy_font(fuente);
    al_destroy_display(ventana);
}

// Espacio reservado para el modo inteligente (ej. BFS, A* o Greedy)
void jugarModoInteligente(const string& alias){
    cout << "\nModo Inteligente seleccionado para el jugador: " << alias << endl;
    cout << "Este modo aun esta en desarrollo (aqui conectaremos el algoritmo de busqueda)." << endl;
}

int main(){
    srand(time(0));

    string alias;
    cout << "Ingresa tu alias (sin espacios): ";
    cin >> alias;

    int opcion = 0;
    do {
        cout << "\n=== SELECCIONA UN MODO DE JUEGO ===" << endl;
        cout << "1. Manual" << endl;
        cout << "2. Inteligente" << endl;
        cout << "Opcion: ";

        if(!(cin >> opcion)){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            opcion = 0;
            cout << "Entrada invalida. Intenta de nuevo." << endl;
            continue;
        }

        if(opcion != 1 && opcion != 2){
            cout << "Opcion no valida. Elige 1 o 2." << endl;
        }
    } while(opcion != 1 && opcion != 2);

    Puntuaciones puntuaciones;

    if(opcion == 1){
        jugarModoManual(alias, puntuaciones);
    } else if(opcion == 2){
        jugarModoInteligente(alias);
    }

    return 0;
}