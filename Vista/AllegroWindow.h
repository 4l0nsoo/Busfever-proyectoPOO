/**
 * @file AllegroWindow.h
 * @brief Declaración de la clase AllegroWindow.
 *
 * @details
 * Encapsula la inicialización y administración de la ventana principal del
 * juego en Allegro 5: activa los complementos gráficos (imágenes, primitivas,
 * fuentes, teclado y mouse), calcula el factor de escala para adaptarse a la
 * resolución del monitor, gestiona la cola de eventos y el temporizador de
 * 60 FPS, y libera los recursos al finalizar.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   AllegroWindow
 *
 * Responsabilidades:
 *   - Inicializar Allegro 5 y sus addons de teclado, mouse, imágenes, primitivas y fuentes.
 *   - Ajustar el directorio de trabajo a la raíz del proyecto para localizar assets y niveles.
 *   - Crear y escalar la ventana gráfica según la resolución disponible en pantalla.
 *   - Gestionar la cola de eventos, el temporizador de cuadros (60 FPS) y el cursor del mouse.
 *   - Convertir coordenadas físicas del mouse a coordenadas lógicas (toLogical()).
 *   - Liberar de forma segura el temporizador, la cola de eventos y el display.
 *
 * Colaboradores:
 *   - SceneLayout:
 *       * Provee las dimensiones lógicas base (WIDTH x HEIGHT) del escenario.
 *   - Scenery y renderizadores de Vista:
 *       * Dibujan los elementos visuales sobre el contexto gráfico administrado por AllegroWindow.
 *
 * -----------------------------------------------------------------------------
 *
 * Información del Curso y Autores:
 * Proyecto: Bus Fever Party
 * Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
 * Universidad del Valle
 *
 * @author Santiago Caicedo Cabrera (202617249), Gabriela Castaño Castillo (202617194),
 *         Luis Felipe Mosquera Machado (202617429), Alonso Javier Diaz Véliz (202616775),
 *         Jesús Rodrigo Arango Arias (202619236)
 * @email santiago.caicedo.cabrera@correounivalle.edu.co,
 *        gabriela.castano@correounivalle.edu.co,
 *        luis.felipe.mosquera@correounivalle.edu.co,
 *        alonso.diaz@correounivalle.edu.co,
 *        arango.jesus@correounivalle.edu.co
 * @date 8 de diciembre de 2026
 *
 * Este es un proyecto del curso FPOO de la Universidad del Valle,
 * desarrollado con fines académicos. Puede ser utilizado con fines
 * académicos dando los créditos de la autoría.
 */

#pragma once

// Trae lo básico de Allegro: ventana, eventos, teclado, mouse y temporizador.
// Ej: sin este include, el compilador no sabe qué es ALLEGRO_DISPLAY.
#include <allegro5/allegro.h>

// Trae std::string para recibir el título de la ventana.
// Ej: "Bus Fever Party! FPOO-C++ Edition".
#include <string>

class AllegroWindow {
private:
    // Puntero a la ventana del juego (nullptr mientras no se haya creado).
    // Ej: al_create_display(576, 1024) devuelve este puntero.
    ALLEGRO_DISPLAY* display;

    // Fila donde Allegro anota lo que pasa: teclas, clics, cerrar ventana, temporizador...
    // Ej: si el usuario presiona ESC, llega un evento ALLEGRO_EVENT_KEY_DOWN.
    ALLEGRO_EVENT_QUEUE* eventQueue;

    // Reloj que avisa cada cierto tiempo que hay que volver a dibujar.
    // Ej: a 60 cuadros por segundo avisa cada 1/60 = 0.016 segundos.
    ALLEGRO_TIMER* timer;

    // Cuánto se agranda o reduce el dibujo para que quepa en la pantalla.
    // Ej: 1.0 = tamaño real; 0.7 = la ventana se ve al 70 %.
    float scale;

    // Cambia la carpeta de trabajo a la carpeta del proyecto (donde está assets).
    // Ej: así "assets/escenario.png" se encuentra aunque el .exe esté dentro de Vista/.
    void useProjectFolder();

    // Calcula la escala para que la ventana quepa a lo alto de la pantalla.
    // Ej: en una pantalla de 768 px de alto la ventana se reduce a ~0.65.
    float computeScale() const;

public:
    // Constructor: deja todo en nullptr, todavía no abre nada.
    // Ej: AllegroWindow window; crea el objeto sin mostrar la ventana.
    AllegroWindow();

    // Destructor: destruye el temporizador, la cola y la ventana.
    // Ej: se llama solo cuando window sale del main.
    ~AllegroWindow();

    // Cambia el cursor a la flecha o a la mano según el parámetro.
    void setPointerCursor(bool pointer);

    // Se prohíbe copiar la ventana: dos objetos destruirían la misma ventana.
    // Ej: AllegroWindow otra = window; da error de compilación (y está bien que lo dé).
    AllegroWindow(const AllegroWindow&) = delete;

    // Se prohíbe asignar una ventana a otra por la misma razón.
    // Ej: otra = window; también da error de compilación.
    AllegroWindow& operator=(const AllegroWindow&) = delete;

    // Enciende Allegro y abre la ventana; retorna false si algo falla.
    // Ej: if (!window.initialize("Mi juego")) return 1;
    bool initialize(const std::string& title);

    // Pone a andar el temporizador de 60 cuadros por segundo.
    // Ej: se llama justo antes de entrar al ciclo principal del juego.
    void startTimer();

    // Espera (sin gastar procesador) a que llegue un evento y lo guarda.
    // Ej: window.waitForEvent(event); luego se revisa event.type.
    void waitForEvent(ALLEGRO_EVENT& event);

    // Dice si ya no quedan eventos pendientes en la cola.
    // Ej: se dibuja solo cuando la cola está vacía, para no atrasarse.
    bool isEventQueueEmpty() const;

    // Muestra en pantalla todo lo que se dibujó "a escondidas".
    // Ej: sin esto la ventana se queda en negro.
    void present();

    // Cambia el texto de la barra de título de la ventana.
    // Ej: window.setTitle("Bus Fever Party! - Nivel 3 (Dificil)");
    void setTitle(const std::string& title);

    // Retorna los segundos que pasan entre dos tics del temporizador.
    // Ej: 0.0166 a 60 cuadros por segundo; sirve para avanzar las animaciones.
    double getFrameSeconds() const;

    // Convierte una coordenada del mouse (en la ventana) a coordenada del diseño (576 x 1024).
    // Ej: con escala 0.77, un clic en x = 222 corresponde a x = 288 (el centro).
    float toLogical(int windowPixel) const;

    // Retorna la escala con la que se está mostrando la ventana.
    // Ej: 0.77 si la ventana se ve al 77 % del tamaño real.
    float getScale() const;
};
