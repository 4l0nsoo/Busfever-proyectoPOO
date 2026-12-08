/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase WinMenu. Define la disposición
    de las tres opciones posteriores a la victoria y renderiza el encabezado y
    mensaje final sobre el panel base MenuPanel.

    Autores:
    - Santiago Caicedo Cabrera (202617249) - santiago.caicedo.cabrera@correounivalle.edu.co
    - Gabriela Castaño Castillo (202617194) - gabriela.castano@correounivalle.edu.co
    - Luis Felipe Mosquera Machado (202617429) - luis.felipe.mosquera@correounivalle.edu.co
    - Alonso Javier Diaz Véliz (202616775) - alonso.diaz@correounivalle.edu.co
    - Jesús Rodrigo Arango Arias (202619236) - arango.jesus@correounivalle.edu.co

    Fecha: 8 de diciembre de 2026

    Este es un proyecto del curso FPOO de la Universidad del Valle,
    desarrollado con fines académicos. Puede ser utilizado con fines
    académicos dando los créditos de la autoría.
*/
#include "WinMenu.h"

namespace {

// Rectángulo del panel de victoria (un poco más alto que PauseMenu para caber 3 botones).
const float PANEL_LEFT = 88.0f;
const float PANEL_TOP = 290.0f;
const float PANEL_RIGHT = 488.0f;
const float PANEL_BOTTOM = 760.0f;

// Bordes de los botones (mismo ancho que PauseMenu: 320 px).
const float BUTTON_LEFT = 128.0f;
const float BUTTON_RIGHT = 448.0f;

const float BUTTON_HEIGHT = 64.0f;
const float NEXT_TOP = 445.0f;
const float RESTART_TOP = 527.0f;
const float MENU_TOP = 609.0f;

}

WinMenu::WinMenu() : MenuPanel(PANEL_LEFT, PANEL_TOP, PANEL_RIGHT, PANEL_BOTTOM), levelName("") {
    // Boton para guardar el record del jugador en el archivo de puntuaciones.
    addButton(MenuOption::SaveScore, "Guardar Record", "", al_map_rgb(67, 184, 90), al_map_rgb(42, 133, 64),
              BUTTON_LEFT, NEXT_TOP, BUTTON_RIGHT, NEXT_TOP + BUTTON_HEIGHT);

    // Botón naranja para repetir el nivel actual.
    addButton(MenuOption::Restart, "Jugar de nuevo", "", al_map_rgb(246, 168, 38), al_map_rgb(196, 120, 10),
              BUTTON_LEFT, RESTART_TOP, BUTTON_RIGHT, RESTART_TOP + BUTTON_HEIGHT);

    // Botón gris/azul para volver al menú principal (reutiliza MenuOption::Retire).
    addButton(MenuOption::Retire, "Menú principal", "", al_map_rgb(122, 130, 154), al_map_rgb(84, 90, 112),
              BUTTON_LEFT, MENU_TOP, BUTTON_RIGHT, MENU_TOP + BUTTON_HEIGHT);

}

void WinMenu::setLevelName(const std::string& name) {
    levelName = name;
}

void WinMenu::drawHeader() const {
    // Título en verde éxito.
    drawCenteredText(getTitleFont(), al_map_rgb(42, 133, 64), getPanelTop() + 30, "¡Ganaste!");

    // Subtítulo con el nivel completado.
    drawCenteredText(getSmallFont(), al_map_rgb(112, 120, 150), getPanelTop() + 86,
                     levelName + " completado");

    drawSeparator(getPanelTop() + 124);
}

void WinMenu::drawFooter() const {
    drawCenteredText(getSmallFont(), al_map_rgb(140, 147, 175),
                     getPanelBottom() - 16 - al_get_font_line_height(getSmallFont()),
                     "¡Todos los pasajeros a bordo!");
}