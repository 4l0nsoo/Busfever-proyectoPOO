/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase NextPlayerMenu. Define los
    botones de transición entre turnos y dibuja la puntuación obtenida por el
    jugador 1 antes de ceder el control al jugador 2.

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
#include "NextPlayerMenu.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <string>

NextPlayerMenu::NextPlayerMenu()
    : MenuPanel(66.0f, 255.0f, 510.0f, 770.0f) {

    addButton(
        MenuOption::Resume, // Iniciar el turno 2
        "Jugar turno 2", "",
        al_map_rgb(67, 184, 90),
        al_map_rgb(42, 133, 64),
        116.0f, 568.0f, 460.0f, 642.0f
    );

    addButton(
        MenuOption::Retire, // Cancelar competicion
        "Menu principal", "",
        al_map_rgb(120, 131, 155),
        al_map_rgb(83, 94, 119),
        116.0f, 661.0f, 460.0f, 735.0f
    );
}

void NextPlayerMenu::setPlayer1Score(int score) {
    player1Score = score;
}

void NextPlayerMenu::setLevelName(const std::string& name) {
    levelName = name;
}

void NextPlayerMenu::drawHeader() const {
    const ALLEGRO_COLOR dark = al_map_rgb(40, 52, 82);
    const ALLEGRO_COLOR muted = al_map_rgb(112, 122, 148);

    drawCenteredText(getTitleFont(), dark, 285.0f, "Turno terminado");
    drawCenteredText(getSmallFont(), muted, 353.0f,
                     levelName.empty() ? "Multijugador" : levelName);
    drawSeparator(393.0f);
    drawCenteredText(getSmallFont(), muted, 420.0f,
                     "Puntuacion del jugador 1");
    drawCenteredText(getTitleFont(), dark, 452.0f,
                     std::to_string(player1Score));
    drawCenteredText(getButtonFont(), dark, 517.0f,
                     "Turno del jugador 2");
}

void NextPlayerMenu::drawFooter() const {
    // Los dos botones ocupan la zona inferior del panel.
}
