/**
 * @file PauseMenu.h
 * @brief Declaración de la clase PauseMenu, derivada de MenuPanel.
 *
 * @details
 * Menú emergente que suspende temporalmente la partida en curso cuando el
 * jugador presiona el botón de pausa o las teclas ESC/P. Hereda de MenuPanel
 * y proporciona las opciones para reanudar el juego ("Continuar") o abandonar
 * la partida actual ("Retirarse").
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   PauseMenu (hereda públicamente de MenuPanel)
 *
 * Responsabilidades:
 *   - Configurar los botones de acción "Continuar" y "Retirarse".
 *   - Almacenar el nombre del nivel activo para mostrarlo en el encabezado (setLevelName()).
 *   - Renderizar el título de pausa, el nivel actual y los atajos de teclado (drawHeader() / drawFooter()).
 *
 * Colaboradores:
 *   - MenuPanel:
 *       * Clase base de la cual hereda el panel superpuesto, fuentes y botones.
 *   - SceneryWindow:
 *       * Muestra este menú al pausar la partida y procesa la decisión del jugador.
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

class PauseMenu : public MenuPanel {
private:
    // Nombre del nivel que se está jugando, para mostrarlo debajo de "Pausa".
    // Ej: "Nivel 2 (Normal)".
    std::string levelName;

protected:
    // Dibuja "Pausa" y el nombre del nivel.
    // Ej: "Pausa" en grande y "Nivel 1 (Fácil)" en gris.
    void drawHeader() const override;

    // Dibuja al pie la ayuda de teclado.
    // Ej: "ESC o P = continuar".
    void drawFooter() const override;

public:
    // Crea el panel y sus dos botones.
    // Ej: PauseMenu pauseMenu; y luego pauseMenu.loadFonts("C:/Windows/Fonts/arialbd.ttf");
    PauseMenu();

    // Cambia el nombre del nivel que se muestra.
    // Ej: pauseMenu.setLevelName("Nivel 3 (Difícil)");
    void setLevelName(const std::string& name);
};
