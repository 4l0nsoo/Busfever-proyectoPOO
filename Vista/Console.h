/**
 * @file Console.h
 * @brief Declaración de la clase Console.
 *
 * @details
 * Provee la interfaz de entrada y salida por consola para el juego Bus Fever Party.
 * Permite visualizar el tablero de tráfico en formato textual alineado con
 * identificadores y flechas de dirección, mostrar mensajes de estado y error,
 * y leer comandos tanto de forma bloqueante como no bloqueante (_kbhit/_getch).
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   Console
 *
 * Responsabilidades:
 *   - Renderizar el estado actual del tablero de tráfico en consola (printBoard()).
 *   - Leer comandos ingresados por el usuario de forma síncrona (readCommand()) o asíncrona (tryReadCommand()).
 *   - Mostrar mensajes informativos, errores y notificaciones de victoria o derrota.
 *
 * Colaboradores:
 *   - Traffic y Vehicle:
 *       * Consulta la matriz de ocupación y las direcciones de los vehículos para imprimir el tablero.
 *   - ConsoleGame y SceneryWindow:
 *       * Utilizan Console para interactuar con el jugador en modo texto o en paralelo a Allegro.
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
#include "../Modelo/Traffic.h"

class Console {
private:
    // Lo que el usuario ha escrito y todavía no termina con Enter.
    // Ej: "1" mientras está escribiendo "12".
    std::string pendingInput;

public:
    void printBoard(const Traffic& traffic) const;//imprime el tablero despues que traffic lo haya convertido en matriz
    std::string readCommand() const;
    void printMessage(const std::string& message) const;//auxiliar para imprimir en consola
    void printError(const std::string& error) const;//imprime el mensaje de error
    void printWin() const;//imprime el mensaje de victoria
    void printLoss() const;//imprime el mensaje de derrota

    // Lee lo que se escribe SIN detener el programa; retorna true cuando se presiona Enter.
    // Ej: mientras la ventana de Allegro sigue animando, el usuario escribe "12" + Enter.
    // A diferencia de readCommand(), no se queda esperando: si no hay nada escrito, retorna false.
    bool tryReadCommand(std::string& command);
};
