/**
 * @file LevelCatalog.h
 * @brief Definición de la clase LevelCatalog y del enum class Difficulty.
 *
 * @details
 * Relaciona cada nivel de dificultad (Easy, Normal, Hard) con su archivo plano
 * (.txt), su número identificador y su nombre legible. Permite que el resto
 * del sistema solicite niveles por dificultad sin acoplarse a rutas fijas.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   LevelCatalog
 *
 * Responsabilidades:
 *   - Obtener la ruta del archivo .txt correspondiente a cada Difficulty.
 *   - Proveer el nombre legible y el número entero asociado a cada nivel.
 *   - Convertir un número entero (1, 2 o 3) en un valor válido de Difficulty.
 *
 * Colaboradores:
 *   - Controller:
 *       * Consulta la ruta del archivo correspondiente a la dificultad elegida.
 *   - Vista (Consola / Interfaz gráfica):
 *       * Consulta los nombres y números de los niveles disponibles.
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

// Trae std::string para las rutas y los nombres de los niveles.
// Ej: "nivel1_facil.txt".
#include <string>

// Niveles de dificultad del juego; el número es el número del nivel.
// Ej: Difficulty::Normal vale 2 y carga nivel2_normal.txt.
enum class Difficulty {
    Easy = 1,
    Normal = 2,
    Hard = 3
};

class LevelCatalog {
public:
    // Retorna la ruta del archivo .txt de la dificultad pedida.
    // Ej: LevelCatalog::getFilePath(Difficulty::Hard) da "nivel3_dificil.txt".
    static std::string getFilePath(Difficulty difficulty);

    // Retorna el nombre de la dificultad para mostrarlo al usuario.
    // Ej: LevelCatalog::getName(Difficulty::Easy) da "Fácil".
    static std::string getName(Difficulty difficulty);

    // Retorna el número del nivel.
    // Ej: LevelCatalog::getNumber(Difficulty::Normal) da 2.
    static int getNumber(Difficulty difficulty);

    // Convierte un número en dificultad; retorna false si el número no existe.
    // Ej: fromNumber(3, d) deja d = Difficulty::Hard y retorna true; fromNumber(7, d) retorna false.
    static bool fromNumber(int number, Difficulty& difficulty);
};
