#include "ModoManual.h"
#include "Tablero.h"
#include "AEstrella.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Funciones auxiliares para dibujar el tablero y los botones en la ventana de Allegro
namespace {
    const int TAM_CASILLA = 120;
    const int ANCHO_VENTANA = TAM_CASILLA * 3;
    const int ALTO_TABLERO = TAM_CASILLA * 3;
    const int ALTO_PANEL_BOTON = 70;
    const int ALTO_VENTANA = ALTO_TABLERO + ALTO_PANEL_BOTON;

    // Coordenadas de los dos botones inferiores: [Inicio] [Sugerir]
    const float BTN_Y1 = ALTO_TABLERO + 12.0f;
    const float BTN_Y2 = ALTO_VENTANA - 12.0f;

    const float INICIO_X1 = 20.0f;
    const float INICIO_X2 = ANCHO_VENTANA / 2.0f - 10.0f;

    const float ACCION_X1 = ANCHO_VENTANA / 2.0f + 10.0f;
    const float ACCION_X2 = ANCHO_VENTANA - 20.0f;

    vector<int> tableroAVector(Tablero& t){
        vector<int> estado(9);
        for(int i = 0; i < 3; i++){
            for(int j = 0; j < 3; j++){
                estado[i * 3 + j] = t.obtenerCasilla(i, j);
            }
        }
        return estado;
    }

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

    void dibujarTableroManual(
        Tablero& t,
        ALLEGRO_FONT* fuente,
        int sugeridaFila,
        int sugeridaCol,
        bool juegoTerminado
    ){
        al_clear_to_color(al_map_rgb(30, 30, 30));

        for(int i = 0; i < 3; i++){
            for(int j = 0; j < 3; j++){
                int valor = t.obtenerCasilla(i, j);
                if(valor == 0) continue;

                float x = j * TAM_CASILLA;
                float y = i * TAM_CASILLA;

                bool esSugerida = (i == sugeridaFila && j == sugeridaCol);
                ALLEGRO_COLOR colorFicha = esSugerida
                    ? al_map_rgb(225, 165, 30)
                    : al_map_rgb(70, 130, 200);

                al_draw_filled_rectangle(
                    x + 4, y + 4,
                    x + TAM_CASILLA - 4, y + TAM_CASILLA - 4,
                    colorFicha
                );

                if(esSugerida){
                    al_draw_rectangle(
                        x + 4, y + 4,
                        x + TAM_CASILLA - 4, y + TAM_CASILLA - 4,
                        al_map_rgb(255, 240, 150),
                        4
                    );
                }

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

        // Botón derecho: "Sugerir"
        ALLEGRO_COLOR colorSugerir = juegoTerminado
            ? al_map_rgb(90, 95, 105)
            : al_map_rgb(210, 140, 25);

        dibujarBoton(
            fuente,
            ACCION_X1, BTN_Y1, ACCION_X2, BTN_Y2,
            colorSugerir,
            "Sugerir"
        );

        al_flip_display();
    }
}

string ModoManual::obtenerNombreModo() const {
    return "Manual";
}

void ModoManual::ejecutar(){
    if(!al_init() || !al_init_primitives_addon() || !al_init_font_addon() || !al_install_mouse()){
        cerr << "Error al inicializar Allegro." << endl;
        return;
    }

    ALLEGRO_DISPLAY* ventana = al_create_display(ANCHO_VENTANA, ALTO_VENTANA);
    if(!ventana){
        cerr << "Error al crear la ventana." << endl;
        return;
    }
    al_set_window_title(
        ventana,
        ("8-puzzle (" + obtenerNombreModo() + " - N" + to_string(nivelActual.getNumeroNivel()) + ") - " + aliasJugador).c_str()
    );

    ALLEGRO_FONT* fuente = al_create_builtin_font();
    ALLEGRO_EVENT_QUEUE* cola = al_create_event_queue();
    al_register_event_source(cola, al_get_display_event_source(ventana));
    al_register_event_source(cola, al_get_mouse_event_source());

    Tablero t;
    t.reiniciarTablero();
    t.mezclarTablero(nivelActual.getMovimientosMezcla());

    const vector<int> estadoMeta = {1, 2, 3, 4, 5, 6, 7, 8, 0};

    int sugeridaFila = -1;
    int sugeridaCol = -1;
    bool juegoTerminado = false;
    bool salir = false;

    dibujarTableroManual(t, fuente, sugeridaFila, sugeridaCol, juegoTerminado);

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
            bool clicEnSugerir = (mx >= ACCION_X1 && mx <= ACCION_X2 && my >= BTN_Y1 && my <= BTN_Y2);

            if(clicEnInicio){
                cout << "\nRegresando al menu de inicio..." << endl;
                salir = true;
            }
            else if(!juegoTerminado && clicEnSugerir){
                vector<int> estadoActual = tableroAVector(t);
                int fSug = -1, cSug = -1;

                if(AEstrella::sugerirMovimiento(estadoActual, estadoMeta, fSug, cSug)){
                    sugeridaFila = fSug;
                    sugeridaCol = cSug;
                    int fichaSugerida = t.obtenerCasilla(sugeridaFila, sugeridaCol);
                    cout << "[Sugerencia A*] Mueve la ficha " << fichaSugerida << " en fila " << sugeridaFila << ", columna " << sugeridaCol << "." << endl;
                } else {
                    cout << "[Sugerencia A*] No se pudo calcular una sugerencia en este momento." << endl;
                }

                dibujarTableroManual(t, fuente, sugeridaFila, sugeridaCol, juegoTerminado);
            }
            else if(!juegoTerminado && my < ALTO_TABLERO){
                int columna = static_cast<int>(mx) / TAM_CASILLA;
                int fila = static_cast<int>(my) / TAM_CASILLA;

                if(t.moverCasilla(fila, columna)){
                    sugeridaFila = -1;
                    sugeridaCol = -1;
                }

                if(t.estaResuelto()){
                    juegoTerminado = true;
                    dibujarTableroManual(t, fuente, sugeridaFila, sugeridaCol, juegoTerminado);

                    int movimientos = t.obtenerMovimientos();
                    int puntosObtenidos = puntuaciones.calcularPuntos(movimientos, nivelActual.getMultiplicadorPuntos());

                    puntuaciones.acumularPuntos(aliasJugador, puntosObtenidos);

                    al_set_window_title(ventana, "8-puzzle - Resuelto!");
                    cout << "\n¡Puzzle resuelto!" << endl;
                    cout << "Jugador: " << aliasJugador << " | Nivel: " << nivelActual.getNombre() << endl;
                    cout << "Movimientos: " << movimientos << endl;
                    cout << "Puntos asignados: " << puntosObtenidos << endl;
                    cout << endl;
                    puntuaciones.mostrarReporte();
                }
                else if(nivelActual.tieneLimiteMovimientos() && t.obtenerMovimientos() >= nivelActual.getLimiteMovimientos()){
                    juegoTerminado = true;
                    dibujarTableroManual(t, fuente, sugeridaFila, sugeridaCol, juegoTerminado);

                    al_set_window_title(ventana, "8-puzzle - Limite alcanzado");
                    cout << "\nSe alcanzo el limite de " << nivelActual.getLimiteMovimientos() << " movimientos en el Nivel " << nivelActual.getNombre() << ". No se asignaron puntos." << endl;
                }
                else {
                    dibujarTableroManual(t, fuente, sugeridaFila, sugeridaCol, juegoTerminado);
                }
            }
        }
    }

    al_destroy_event_queue(cola);
    al_destroy_font(fuente);
    al_destroy_display(ventana);
}