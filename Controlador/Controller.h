/**
 * @file Controller.h
 * @brief Declaración de la clase Controller (patrón MVC).
 *
 * @details
 * Actúa como el intermediario entre la Vista (consola / interfaz gráfica) y el
 * Modelo del juego Bus Fever Party. Interpreta los comandos del usuario, coordina
 * la carga de niveles según su dificultad, gestiona el flujo de vehículos desde
 * el tablero hacia el parqueadero y evalúa las condiciones de victoria y derrota.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   Controller
 *
 * Responsabilidades:
 *   - Cargar niveles a partir de una ruta de archivo o una dificultad (Difficulty).
 *   - Validar e interpretar comandos del jugador para despachar vehículos del tablero.
 *   - Coordinar el traslado de vehículos entre Traffic y Parking, y el embarque
 *     de pasajeros en WaitingRoom.
 *   - Evaluar el estado de la partida (victoria en win() y derrota en lose()).
 *   - Exponer el gestor de puntuación (ScoreManager) y la dificultad actual.
 *
 * Colaboradores:
 *   - Traffic:
 *       * Consulta vehículos por ID, verifica salida libre (canExit) y los retira.
 *   - Parking:
 *       * Verifica disponibilidad de cupos, recibe vehículos y aloja el ScoreManager.
 *   - WaitingRoom:
 *       * Limpia, rellena desde la fila estática y despacha pasajeros hacia buses.
 *   - Queue:
 *       * Almacena los grupos de pasajeros iniciales al cargar un nivel.
 *   - ILevelLoader / TextLevelLoader:
 *       * Carga los datos del nivel en Traffic y Queue aplicando inversión de dependencias.
 *   - LevelCatalog:
 *       * Resuelve la ruta del archivo correspondiente a cada Difficulty.
 *   - ScoreManager:
 *       * Reinicia y consulta el puntaje acumulado de la partida.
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
#include <string>
#include <chrono>
#include "../Modelo/Traffic.h"
#include "../Modelo/Parking.h"
#include "../Modelo/WaitingRoom.h"
#include "../Modelo/Queue.h"
#include "../Modelo/ScoreManager.h"
// Interfaz para cargar niveles (el Controller depende de ella, no de una clase concreta).
// Ej: hoy se usa TextLevelLoader; mañana podría ser un cargador de JSON.
#include "ILevelLoader.h"
// Cargador de niveles desde archivos .txt que se usa por defecto.
// Ej: lee nivel1_facil.txt, nivel2_normal.txt y nivel3_dificil.txt.
#include "TextLevelLoader.h"
// Tabla que relaciona cada dificultad con su archivo .txt.
// Ej: Difficulty::Hard -> "nivel3_dificil.txt".
#include "LevelCatalog.h"

class Controller {
private:
    Traffic& traffic;
    Parking& parking;
    WaitingRoom& waitingRoom;
    Queue& queue;

    // Cargador de archivos .txt que se usa cuando no se entrega otro.
    // Ej: el constructor de 4 parámetros usa este.
    TextLevelLoader defaultLoader;

    // Cargador que realmente se usa (referencia a la interfaz).
    // Ej: apunta a defaultLoader o al cargador que se pase en el constructor.
    const ILevelLoader& levelLoader;

    // Dificultad del último nivel cargado.
    // Ej: después de loadLevel(Difficulty::Normal) vale Difficulty::Normal.
    Difficulty currentDifficulty;

public:
    Controller(Traffic& t, Parking& p, WaitingRoom& w, Queue& q)
        : traffic(t), parking(p), waitingRoom(w), queue(q),
          levelLoader(defaultLoader), currentDifficulty(Difficulty::Easy) {}

    // Constructor que recibe otro cargador de niveles (inversión de dependencias).
    // Ej: Controller controller(traffic, parking, waitingRoom, queue, cargadorJson);
    Controller(Traffic& t, Parking& p, WaitingRoom& w, Queue& q, const ILevelLoader& loader)
        : traffic(t), parking(p), waitingRoom(w), queue(q),
          levelLoader(loader), currentDifficulty(Difficulty::Easy) {}

    // Interpreta un comando como "mover bus 10 arriba" y ejecuta la acción.
    // Devuelve false si no se entendió el comando.
    bool processCommand(const std::string& command);// interpretar comando

    // Carga el nivel desde un archivo y llena la fila rotatoria; lanza excepción si falla.
    // Ej: controller.loadLevel("nivel1_facil.txt");
    void loadLevel(const std::string& path);

    // Carga el nivel de la dificultad pedida (busca su archivo en LevelCatalog).
    // Ej: controller.loadLevel(Difficulty::Hard); carga nivel3_dificil.txt.
    void loadLevel(Difficulty difficulty);

    // Retorna la dificultad del último nivel cargado.
    // Ej: sirve para mostrar "Nivel 2 - Normal" en la ventana.
    Difficulty getCurrentDifficulty() const;

    // Retorna true cuando ya no queda ningún pasajero esperando (victoria).
    bool win() const;

    //parking lleno y ningún pasajero esperando coincide con el color de un bus estacionado
    bool lose() const;

    const ScoreManager& getScoreManager() const; // Retorna el gestor de puntuación del parqueadero
};

