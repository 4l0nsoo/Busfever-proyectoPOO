/**
 * @file ScoreManager.h
 * @brief Declaración de la clase ScoreManager.
 *
 * @details
 * Administra el sistema de puntuación dinámica de la partida en Bus Fever Party.
 * Calcula los puntos obtenidos al despachar vehículos llenos aplicando
 * multiplicadores por racha de colores consecutivos (combo) y por rapidez
 * entre despachos consecutivos.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   ScoreManager
 *
 * Responsabilidades:
 *   - Calcular y acumular puntos al despachar un vehículo según su color y tiempo (score()).
 *   - Mantener el seguimiento de rachas consecutivas del mismo color (máximo x3) y tiempo transcurrido.
 *   - Proveer el puntaje total acumulado (getPoints()) y reiniciarlo al cambiar de nivel (reset()).
 *
 * Colaboradores:
 *   - Parking:
 *       * Invoca score() cada vez que un vehículo completo abandona el parqueadero.
 *   - WaitingRoom:
 *       * Transfiere la referencia de ScoreManager y el tiempo actual durante el despacho.
 *   - Controller y Vista:
 *       * Reinician y consultan el puntaje actual para mostrarlo en pantalla o guardarlo en Leaderboard.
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

class ScoreManager {
private:
    int points = 0;       // Acumulador de puntos
    int lastColor = -1;    // Último color despachado
    int streak = 0;        // Cantidad consecutiva del mismo color
    double lastTime = -1;  // Instante del último despacho

public:
    int score(int color, double currentTime);
    int getPoints() const;
    void reset();
};