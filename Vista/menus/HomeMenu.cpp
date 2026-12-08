/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase HomeMenu. Configura la geometría
    y colores de los botones de modo de juego y dibuja el encabezado y pie
    de página del menú inicial sobre el panel base MenuPanel.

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
#include "HomeMenu.h"

HomeMenu::HomeMenu()
    : MenuPanel(60.0f, 240.0f, 516.0f, 840.0f) {

    const float left = 118.0f;
    const float right = 458.0f;
    const float height = 76.0f;
    const float gap = 94.0f;
    const float firstTop = 440.0f;

    const MenuOption options[] = {
        MenuOption::SinglePlayer,
        MenuOption::Multiplayer,
        MenuOption::Leaderboard,
        MenuOption::Exit
    };

    const std::string labels[] = {
        "Un jugador",
        "Multijugador",
        "Leaderboard",
        "Salir"
    };

    const ALLEGRO_COLOR faces[] = {
        al_map_rgb(67, 184, 90),
        al_map_rgb(246, 168, 38),
        al_map_rgb(75, 145, 220),
        al_map_rgb(122, 130, 154)
    };

    const ALLEGRO_COLOR sides[] = {
        al_map_rgb(42, 133, 64),
        al_map_rgb(196, 120, 10),
        al_map_rgb(43, 92, 165),
        al_map_rgb(84, 90, 112)
    };

    for (int i = 0; i < 4; ++i) {
        const float top = firstTop + i * gap;

        addButton(
            options[i],
            labels[i],
            "",
            faces[i],
            sides[i],
            left,
            top,
            right,
            top + height
        );
    }
}

void HomeMenu::drawHeader() const {
    const ALLEGRO_COLOR dark = al_map_rgb(40, 52, 82);

    drawCenteredText(
        getTitleFont(), dark,
        getPanelTop() + 34,
        "Bus Fever Party!"
    );

    drawCenteredText(
        getSmallFont(),
        al_map_rgb(112, 120, 150),
        getPanelTop() + 90,
        "FPOO-C++ Edition"
    );

    drawSeparator(getPanelTop() + 132);

    drawCenteredText(
        getButtonFont(), dark,
        getPanelTop() + 150,
        "Elige un modo"
    );
}

void HomeMenu::drawFooter() const {
    drawCenteredText(
        getSmallFont(),
        al_map_rgb(140, 147, 175),
        getPanelBottom() - 16 -
            al_get_font_line_height(getSmallFont()),
        "Selecciona una opcion"
    );
}
