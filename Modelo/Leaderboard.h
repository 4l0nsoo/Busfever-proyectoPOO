/**
 * @file Leaderboard.h
 * @brief Declaración de la estructura ScoreEntry y la clase Leaderboard.
 *
 * @details
 * Gestiona la tabla de clasificación y persistencia de puntajes máximos del
 * juego Bus Fever Party en un archivo de texto plano. Permite cargar, validar,
 * ordenar de forma descendente y filtrar las puntuaciones por nivel.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   Leaderboard (apoyada en la estructura ScoreEntry)
 *
 * Responsabilidades:
 *   - Cargar registros de puntajes desde un archivo de texto (load()).
 *   - Validar el formato del nombre del jugador (1 a 4 caracteres alfanuméricos),
 *     el puntaje no negativo y el nivel válido (1 a 3).
 *   - Ordenar las entradas de mayor a menor puntaje y guardarlas en disco (save()).
 *   - Proveer consultas generales (getEntries()) o filtradas por nivel (getScoresByLevel()).
 *
 * Colaboradores:
 *   - ScoreEntry:
 *       * Estructura de datos que encapsula nombre, puntos y nivel de cada registro.
 *   - Vista (Consola / Interfaz gráfica) y Controlador:
 *       * Registran nuevas puntuaciones al finalizar partidas y consultan el ranking.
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
#include <vector>

struct ScoreEntry {
    std::string name;
    int points;
    int level;
};

class Leaderboard {
private:
    std::vector<ScoreEntry> entries;
    std::string filePath;

public:
    explicit Leaderboard(
        const std::string& path = "leaderboard.txt"
    );

    bool load();
    bool save() const;

    bool addScore(
        const std::string& name,
        int points,
        int level
    );

    const std::vector<ScoreEntry>& getEntries() const;
    std::vector<ScoreEntry> getScoresByLevel(int level) const;
};
