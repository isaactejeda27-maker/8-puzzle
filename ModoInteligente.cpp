#include "ModoInteligente.h"
#include "AEstrella.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Funciones auxiliares para dibujar el tablero y los botones en la ventana de Allegros
namespace {
    const int TAM_CASILLA = 120;
    const int ANCHO_VENTANA = TAM_CASILLA * 3;
    const int ALTO_TABLERO = TAM_CASILLA * 3;
    const int ALTO_PANEL_BOTON = 70;
    const int ALTO_VENTANA = ALTO_TABLERO + ALTO_PANEL_BOTON;

    const float BTN_Y1 = ALTO_TABLERO + 12.0f;
    const float BTN_Y2 = ALTO_VENTANA - 12.0f;

    const float INICIO_X1 = 20.0f;
    const float INICIO_X2 = ANCHO_VENTANA / 2.0f - 10.0f;

    const float ACCION_X1 = ANCHO_VENTANA / 2.0f + 10.0f;
    const float ACCION_X2 = ANCHO_VENTANA - 20.0f;

    void dibujarBoton(
        ALLEGRO_FONT* fuente,
        float x1, float y1, float x2, float y2,
        ALLEGRO_COLOR colorFondo,
        const char* texto
    ){
        al_draw_filled_rounded_rectangle(x1, y1, x2, y2, 8, 8, colorFondo);
        al_draw_rounded_rectangle(x1, y1, x2, y2, 8, 8, al_map_rgb(220, 220, 220), 2);

        ALLEGRO_TRANSFORM tBtn;
        al_identity_transform(&tBtn);
        al_scale_transform(&tBtn, 2, 2);
        al_translate_transform(&tBtn, (x1 + x2) / 2.0f, (y1 + y2) / 2.0f);
        al_use_transform(&tBtn);

        al_draw_text(
            fuente,
            al_map_rgb(255, 255, 255),
            0,
            -al_get_font_line_height(fuente) / 2.0f,
            ALLEGRO_ALIGN_CENTER,
            texto
        );

        al_identity_transform(&tBtn);
        al_use_transform(&tBtn);
    }

    void dibujarEstado(const vector<int>& estado, ALLEGRO_FONT* fuente, int pasoActual, int totalPasos){
        al_clear_to_color(al_map_rgb(30, 30, 30));

        for(int i = 0; i < 3; i++){
            for(int j = 0; j < 3; j++){
                int valor = estado[i * 3 + j];
                if(valor == 0) continue;

                float x = j * TAM_CASILLA;
                float y = i * TAM_CASILLA;

                al_draw_filled_rectangle(
                    x + 4, y + 4,
                    x + TAM_CASILLA - 4, y + TAM_CASILLA - 4,
                    al_map_rgb(70, 130, 200)
                );

                ALLEGRO_TRANSFORM transformacion;
                al_identity_transform(&transformacion);
                al_scale_transform(&transformacion, 4, 4);
                al_translate_transform(&transformacion, x + TAM_CASILLA / 2, y + TAM_CASILLA / 2);
                al_use_transform(&transformacion);

                al_draw_textf(
                    fuente,
                    al_map_rgb(255, 255, 255),
                    0,
                    -al_get_font_line_height(fuente) / 2.0,
                    ALLEGRO_ALIGN_CENTER,
                    "%d",
                    valor
                );

                al_identity_transform(&transformacion);
                al_use_transform(&transformacion);
            }
        }

        // Botón izquierdo: "Inicio"
        dibujarBoton(
            fuente,
            INICIO_X1, BTN_Y1, INICIO_X2, BTN_Y2,
            al_map_rgb(75, 95, 130),
            "Inicio"
        );

        // Botón derecho: "Siguiente" / "Listo"
        bool completado = (pasoActual >= totalPasos - 1);
        ALLEGRO_COLOR colorBoton = completado ? al_map_rgb(75, 135, 90) : al_map_rgb(45, 155, 110);
        const char* textoBtn = completado ? "Listo" : "Siguiente";

        dibujarBoton(
            fuente,
            ACCION_X1, BTN_Y1, ACCION_X2, BTN_Y2,
            colorBoton,
            textoBtn
        );

        al_flip_display();
    }
}

string ModoInteligente::obtenerNombreModo() const {
    return "Inteligente (A*)";
}

void ModoInteligente::ejecutar(){
    vector<int> estadoInicial;
    vector<int> estadoObjetivo;

    cout << "\n=== " << obtenerNombreModo() << " - Jugador: " << aliasJugador << " | Nivel: " << nivelActual.getNombre() << " ===" << endl;
    AEstrella::leerEstadoConsola("INICIAL", estadoInicial);
    AEstrella::leerEstadoConsola("DESTINO", estadoObjetivo);

    vector<vector<int>> camino;
    cout << "\nCalculando ruta con A*..." << endl;

    if(!AEstrella::resolver(estadoInicial, estadoObjetivo, camino)){
        cout << "No se encontro solucion para los estados ingresados (o no son alcanzables entre si)." << endl;
        return;
    }

    int movimientosNecesarios = static_cast<int>(camino.size()) - 1;
    if(nivelActual.tieneLimiteMovimientos() && movimientosNecesarios > nivelActual.getLimiteMovimientos()){
        cout << "La solucion optima requiere " << movimientosNecesarios << " movimientos, lo cual supera el limite de " << nivelActual.getLimiteMovimientos() << " del Nivel " << nivelActual.getNombre() << "." << endl;
        return;
    }

    int totalPasos = static_cast<int>(camino.size());
    cout << "Ruta encontrada! Movimientos necesarios: " << movimientosNecesarios << endl;
    cout << "Abriendo ventana grafica. Haz clic en 'Siguiente' para avanzar iteracion por iteracion." << endl;

    if(!al_init() || !al_init_primitives_addon() || !al_init_font_addon() || !al_install_mouse()){
        cerr << "Error al inicializar Allegro." << endl;
        return;
    }

    ALLEGRO_DISPLAY* ventana = al_create_display(ANCHO_VENTANA, ALTO_VENTANA);
    if(!ventana){
        cerr << "Error al crear la ventana." << endl;
        return;
    }
    al_set_window_title(ventana, ("8-puzzle (A*) - Paso 0/" + to_string(totalPasos - 1)).c_str());

    ALLEGRO_FONT* fuente = al_create_builtin_font();
    ALLEGRO_EVENT_QUEUE* cola = al_create_event_queue();
    al_register_event_source(cola, al_get_display_event_source(ventana));
    al_register_event_source(cola, al_get_mouse_event_source());

    int pasoActual = 0;
    dibujarEstado(camino[pasoActual], fuente, pasoActual, totalPasos);

    bool salir = false;
    while(!salir){
        ALLEGRO_EVENT evento;
        al_wait_for_event(cola, &evento);

        if(evento.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            salir = true;
        }
        else if(evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN){
            float mx = evento.mouse.x;
            float my = evento.mouse.y;

            bool clicEnInicio = (mx >= INICIO_X1 && mx <= INICIO_X2 && my >= BTN_Y1 && my <= BTN_Y2);
            bool clicEnSiguiente = (mx >= ACCION_X1 && mx <= ACCION_X2 && my >= BTN_Y1 && my <= BTN_Y2);

            if(clicEnInicio){
                cout << "\nRegresando al menu de inicio..." << endl;
                salir = true;
            }
            else if(clicEnSiguiente && pasoActual < totalPasos - 1){
                pasoActual++;
                dibujarEstado(camino[pasoActual], fuente, pasoActual, totalPasos);

                if(pasoActual == totalPasos - 1){
                    al_set_window_title(ventana, ("8-puzzle (A*) - Completado en " + to_string(pasoActual) + " pasos").c_str());
                } else {
                    al_set_window_title(ventana, ("8-puzzle (A*) - Paso " + to_string(pasoActual) + "/" + to_string(totalPasos - 1)).c_str());
                }
            }
        }
    }

    al_destroy_event_queue(cola);
    al_destroy_font(fuente);
    al_destroy_display(ventana);
}