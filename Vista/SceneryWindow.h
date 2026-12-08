/**
 * @file SceneryWindow.h
 * @brief Declaración de la clase SceneryWindow.
 *
 * @details
 * Coordina la ventana gráfica principal de Allegro 5 y su sincronización
 * bidireccional con la consola. Gestiona el ciclo de eventos, el flujo entre
 * pantallas (inicio, selección de dificultad, juego activo, pausa, victoria,
 * derrota, clasificación y modo multijugador por turnos), el audio ambiental y
 * los renderizadores visuales del tablero, parqueadero y pasajeros.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   SceneryWindow
 *
 * Responsabilidades:
 *   - Inicializar la ventana gráfica, los recursos visuales (sprites, escenario, fuentes) y el audio.
 *   - Ejecutar el bucle principal de eventos de Allegro (ratón, teclado y temporizador a 60 FPS).
 *   - Sincronizar los comandos de la consola con las interacciones gráficas de la ventana.
 *   - Administrar las transiciones entre pantallas y los modos un jugador y multijugador.
 *   - Delegar el envío de comandos y carga de niveles al Controller.
 *
 * Colaboradores:
 *   - AllegroWindow:
 *       * Gestiona la ventana nativa, la escala lógica y la cola de eventos de Allegro 5.
 *   - Controller y LevelCatalog:
 *       * Ejecutan las reglas del juego, cargan los niveles y procesan movimientos.
 *   - Console:
 *       * Permite jugar simultáneamente desde la terminal mediante lectura no bloqueante.
 *   - Scenery, BoardRenderer, PassengerRenderer, ParkingRenderer, PauseButton, MuteButton y Menús:
 *       * Componentes IRenderable que actualizan y dibujan cada capa visual según la pantalla activa.
 *   - SpriteBank, LoopingSound, SoundEffect y Leaderboard:
 *       * Proveen los recursos gráficos, pistas de sonido y persistencia de puntajes.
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

// Trae std::string para guardar el título y las rutas.
// Ej: "assets/escenario.png".
#include <string>

// El Controller carga los niveles y procesa los comandos (la lógica no está en la Vista).
// Ej: controller.processCommand("7");
#include "../Controlador/Controller.h"

// Ventana de Allegro (se usa en el método que carga el nivel).
// Ej: para cambiar el título de la ventana.
#include "AllegroWindow.h"

// Consola: donde se juega la solución; la ventana la refleja.
// Ej: console.printBoard(traffic) y console.tryReadCommand(comando).
#include "Console.h"

class SceneryWindow {
private:
    // Pantallas que puede mostrar la ventana.
    // Ej: empieza en Menu, pasa a Playing al elegir un nivel y a Paused al pausar.
    enum class Screen {
        Home,
        Menu,
        Playing,
        Paused,
        Won,
        Lost,
        Leaderboard,
        NameEntry,
        NextPlayer,
        MultiplayerResults,
        Loop,
        Audio,
        Mute,
        Effect
    };

    // Controller que carga los niveles y procesa los comandos.
    // Ej: el mismo controller que crea el main.
    Controller& controller;

    // Tablero del modelo (solo lectura, para dibujar los buses).
    // Ej: traffic.getBuses().
    const Traffic& traffic;

    // Fila estática del modelo (solo lectura, para dibujar los caminos).
    // Ej: queue.getPassengers().
    const Queue& queue;

    // Fila rotatoria del modelo (solo lectura, para dibujar la glorieta).
    // Ej: waitingRoom.getSeats().
    const WaitingRoom& waitingRoom;

    // Parqueadero del modelo (solo lectura, para dibujar los buses estacionados).
    // Ej: parking.getBuses().
    const Parking& parking;

    // Consola conectada a la ventana: misma partida en texto y lugar donde se escriben los IDs.
    // Ej: console.printMessage("Bus enviado al estacionamiento.").
    Console& console;

    // Texto base de la barra de título de la ventana.
    // Ej: "Bus Fever Party! FPOO-C++ Edition".
    std::string title;

    // Ruta de la imagen de fondo, relativa a la carpeta del proyecto.
    // Ej: si mueves la imagen a otra carpeta, solo cambias esta ruta.
    std::string backgroundPath;

    // Ruta de la carpeta de los sprites.
    // Ej: "assets/sprites".
    std::string spritesPath;

    // Ruta de la fuente .ttf de los textos del menú.
    // Ej: "C:/Windows/Fonts/arialbd.ttf".
    std::string fontPath;


    Difficulty currentDifficulty = Difficulty::Easy;
    // Pide al Controller cargar el nivel y actualiza el título; retorna false si falla.
    // Ej: loadLevel(window, Difficulty::Hard) carga nivel3_dificil.txt.
    bool loadLevel(AllegroWindow& window, Difficulty difficulty);

public:
    // Constructor: recibe el Controller, el modelo y la consola, y guarda las rutas.
    // Ej: SceneryWindow sceneryWindow(controller, traffic, queue, waitingRoom, parking, console);
    SceneryWindow(Controller& controller, const Traffic& traffic, const Queue& queue,
                  const WaitingRoom& waitingRoom, const Parking& parking, Console& console,
                  const std::string& title = "Bus Fever Party! FPOO-C++ Edition",
                  const std::string& backgroundPath = "assets/escenario.png",
                  const std::string& spritesPath = "assets/sprites",
                  const std::string& fontPath = "C:/Windows/Fonts/arialbd.ttf");

    // Abre la ventana con el menú y la mantiene conectada con la consola hasta cerrarla.
    // Ej: if (!sceneryWindow.run()) { ...jugar solo por consola... }
    // Retorna false si no se pudo abrir la ventana o faltan imágenes.
    bool run();
};
