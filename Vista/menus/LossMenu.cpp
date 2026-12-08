/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase LossMenu. Define las dimensiones
    del panel superpuesto de derrota, sus botones de reinicio o salida y el
    dibujado de los mensajes informativos correspondientes.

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

#include "LossMenu.h"

namespace {

// Mismas dimensiones exactas que PauseMenu.
const float PANEL_LEFT = 88.0f;
const float PANEL_TOP = 330.0f;
const float PANEL_RIGHT = 488.0f;
const float PANEL_BOTTOM = 720.0f;

const float BUTTON_LEFT = 128.0f;
const float BUTTON_RIGHT = 448.0f;

const float BUTTON_HEIGHT = 70.0f;
const float RETRY_TOP = 490.0f;
const float MENU_TOP = 584.0f;

}

LossMenu::LossMenu() : MenuPanel(PANEL_LEFT, PANEL_TOP, PANEL_RIGHT, PANEL_BOTTOM), levelName("") {
    // Botón naranja/verde para volver a intentar el mismo nivel.
    addButton(MenuOption::Restart, "Reintentar", "", al_map_rgb(246, 168, 38), al_map_rgb(196, 120, 10),
              BUTTON_LEFT, RETRY_TOP, BUTTON_RIGHT, RETRY_TOP + BUTTON_HEIGHT);

    // Botón rojo para regresar al menú principal.
    addButton(MenuOption::Retire, "Menú principal", "", al_map_rgb(234, 75, 67), al_map_rgb(178, 46, 40),
              BUTTON_LEFT, MENU_TOP, BUTTON_RIGHT, MENU_TOP + BUTTON_HEIGHT);
}

void LossMenu::setLevelName(const std::string& name) {
    levelName = name;
}

void LossMenu::drawHeader() const {
    // Título en rojo derrota.
    drawCenteredText(getTitleFont(), al_map_rgb(210, 55, 48), getPanelTop() + 34, "¡Perdiste!");

    // Subtítulo indicando la causa o el nivel.
    drawCenteredText(getSmallFont(), al_map_rgb(112, 120, 150), getPanelTop() + 92,
                     "Parqueadero lleno - " + levelName);

    drawSeparator(getPanelTop() + 132);
}

void LossMenu::drawFooter() const {
    drawCenteredText(getSmallFont(), al_map_rgb(140, 147, 175),
                     getPanelBottom() - 16 - al_get_font_line_height(getSmallFont()),
                     "Sin espacios disponibles");
}