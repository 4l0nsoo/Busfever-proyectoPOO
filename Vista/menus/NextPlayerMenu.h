/**
 * @file NextPlayerMenu.h
 * @brief Declaración de la clase NextPlayerMenu, derivada de MenuPanel.
 *
 * @details
 * Pantalla de transición intermedia en el modo multijugador por turnos que se
 * muestra al concluir la partida del Jugador 1. Informa el puntaje alcanzado
 * por el primer participante y permite iniciar el turno del Jugador 2 o
 * abandonar la competición.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   NextPlayerMenu (hereda públicamente de MenuPanel)
 *
 * Responsabilidades:
 *   - Configurar los botones "Jugar turno 2" y "Menú principal".
 *   - Almacenar el puntaje del primer jugador y el nombre del nivel (setPlayer1Score() / setLevelName()).
 *   - Renderizar el resumen del primer turno y el aviso de cambio de jugador (drawHeader()).
 *
 * Colaboradores:
 *   - MenuPanel:
 *       * Clase base de la cual hereda el panel contenedor, fuentes y botones.
 *   - SceneryWindow:
 *       * Configura el puntaje y nivel al terminar el turno 1 y lanza el segundo turno al confirmar.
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
#include <string>

// Pantalla intermedia entre el turno del jugador 1 y el del jugador 2.
class NextPlayerMenu : public MenuPanel {
private:
    int player1Score = 0;
    std::string levelName;

protected:
    void drawHeader() const override;
    void drawFooter() const override;

public:
    NextPlayerMenu();

    void setPlayer1Score(int score);
    void setLevelName(const std::string& name);
};
