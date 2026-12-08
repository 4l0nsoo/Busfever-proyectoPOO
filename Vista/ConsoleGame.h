/**
 * @file ConsoleGame.h
 * @brief Declaración de la clase ConsoleGame.
 *
 * @details
 * Orquesta el flujo completo de una partida en modo consola cuando no se
 * utiliza la interfaz gráfica de Allegro. Gestiona la selección de dificultad,
 * el ciclo de turnos por teclado y la presentación del resultado final.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   ConsoleGame
 *
 * Responsabilidades:
 *   - Solicitar al jugador la dificultad del nivel y cargarlo mediante Controller (chooseLevel()).
 *   - Ejecutar el bucle principal de turnos mostrando el tablero y leyendo comandos (run()).
 *   - Comunicar el desenlace de la partida (victoria o derrota) al finalizar el ciclo.
 *
 * Colaboradores:
 *   - Controller:
 *       * Carga el nivel seleccionado, procesa los comandos y evalúa win() y lose().
 *   - Console:
 *       * Provee las operaciones de lectura de comandos e impresión en pantalla.
 *   - Traffic:
 *       * Provee el estado de solo lectura del tablero para su visualización por turno.
 *   - LevelCatalog:
 *       * Valida y convierte el número de nivel elegido en un valor de Difficulty.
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
#include "Console.h"
#include "../Controlador/Controller.h"

class ConsoleGame {
private:
    // Controller con la solución del juego (el mismo que usa la ventana).
    // Ej: controller.processCommand("7").
    Controller& controller;

    // Tablero del modelo (solo lectura, para imprimirlo).
    // Ej: console.printBoard(traffic).
    const Traffic& traffic;

    // Consola donde se imprime y se lee.
    // Ej: console.readCommand().
    Console& console;

    // Pide el nivel hasta que se cargue uno; retorna false si el usuario escribe "salir".
    // Ej: el usuario escribe "2" -> se carga el nivel normal.
    bool chooseLevel();

public:
    // Recibe el Controller, el tablero y la consola.
    // Ej: ConsoleGame consoleGame(controller, traffic, console);
    ConsoleGame(Controller& controller, const Traffic& traffic, Console& console);

    // Juega una partida completa por consola.
    // Ej: consoleGame.run(); termina al ganar o al escribir "salir".
    void run();
};
