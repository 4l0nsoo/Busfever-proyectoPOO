/**
 * @file MultiplayerResultsMenu.h
 * @brief Declaración de la clase MultiplayerResultsMenu, derivada de MenuPanel.
 *
 * @details
 * Pantalla de resultados finales para el modo multijugador local por turnos.
 * Hereda de MenuPanel la estructura visual del panel y muestra los puntajes
 * acumulados por ambos jugadores, determina al ganador (o empate) y ofrece
 * las opciones de revancha o regreso al menú inicial.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   MultiplayerResultsMenu (hereda públicamente de MenuPanel)
 *
 * Responsabilidades:
 *   - Configurar los botones de acción "Revancha" y "Menú principal".
 *   - Almacenar las puntuaciones finales de ambos jugadores (setScores()).
 *   - Determinar el ganador de la competición o detectar empate (getWinner()).
 *   - Renderizar el resumen comparativo de puntajes y el resultado (drawHeader()).
 *
 * Colaboradores:
 *   - MenuPanel:
 *       * Clase base de la cual hereda el panel contenedor, fuentes y botones.
 *   - SceneryWindow:
 *       * Asigna los puntajes obtenidos tras finalizar el turno 2 y gestiona la navegación.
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

#include "MenuPanel.h"

// Muestra los puntos de ambos jugadores y el ganador.
class MultiplayerResultsMenu : public MenuPanel {
private:
    int player1Score = 0;
    int player2Score = 0;

protected:
    void drawHeader() const override;
    void drawFooter() const override;

public:
    MultiplayerResultsMenu();

    void setScores(int score1, int score2);
    int getWinner() const; // 0: empate; 1 o 2: jugador ganador
};
