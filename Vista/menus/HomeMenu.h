/**
 * @file HomeMenu.h
 * @brief Declaración de la clase HomeMenu, derivada de MenuPanel.
 *
 * @details
 * Representa la pantalla inicial del juego en la interfaz gráfica de Allegro 5.
 * Hereda de MenuPanel la estructura base del panel, la gestión de botones y
 * la detección del puntero del mouse, presentando las opciones de inicio:
 * Un jugador, Multijugador, Leaderboard y Salir.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   HomeMenu (hereda públicamente de MenuPanel)
 *
 * Responsabilidades:
 *   - Configurar y posicionar los botones principales de modo de juego (HomeMenu()).
 *   - Renderizar el encabezado con el título e instrucción de selección (drawHeader()).
 *   - Renderizar el pie de panel con la indicación al usuario (drawFooter()).
 *
 * Colaboradores:
 *   - MenuPanel:
 *       * Clase base de la cual hereda el renderizado del panel, fuentes y botones.
 *   - SceneryWindow:
 *       * Muestra este menú al iniciar la aplicación y consulta la opción elegida.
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

class HomeMenu : public MenuPanel {
protected:
    void drawHeader() const override;
    void drawFooter() const override;

public:
    HomeMenu();
};
