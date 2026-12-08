/**
 * @file MainMenu.h
 * @brief Declaración de la clase MainMenu, derivada de MenuPanel.
 *
 * @details
 * Menú de selección de dificultad que se muestra tras elegir el modo de juego.
 * Hereda de MenuPanel la estructura del panel y sus botones interactivos,
 * permitiendo elegir entre los niveles 1 (Fácil), 2 (Normal) y 3 (Difícil),
 * o regresar al menú inicial.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   MainMenu (hereda públicamente de MenuPanel)
 *
 * Responsabilidades:
 *   - Construir los botones correspondientes a los tres niveles de dificultad y salida.
 *   - Dibujar el título del juego, subtítulo e instrucción de selección (drawHeader()).
 *   - Mostrar los atajos de teclado disponibles en el pie del panel (drawFooter()).
 *
 * Colaboradores:
 *   - MenuPanel:
 *       * Clase base de la cual hereda el panel, las fuentes y la detección de botones.
 *   - LevelCatalog:
 *       * Provee los nombres descriptivos de cada dificultad para etiquetar los botones.
 *   - SceneryWindow:
 *       * Consulta la dificultad seleccionada y solicita al Controller la carga del nivel.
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

class MainMenu : public MenuPanel {
protected:
    // Dibuja el nombre del juego, el subtítulo y la instrucción.
    // Ej: "Bus Fever Party!", "FPOO-C++ Edition" y "Elige un nivel".
    void drawHeader() const override;

    // Dibuja al pie los atajos de teclado.
    // Ej: "Teclas 1, 2, 3 = nivel | ESC = salir".
    void drawFooter() const override;

public:
    // Crea el panel y sus cuatro botones.
    // Ej: MainMenu menu; y luego menu.loadFonts("C:/Windows/Fonts/arialbd.ttf");
    MainMenu();
};
