/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase MultiplayerResultsMenu. Contiene
    la comparación de puntajes entre el jugador 1 y el jugador 2 y el renderizado
    del panel final de resultados en modo multijugador.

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
#include "MultiplayerResultsMenu.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <string>

MultiplayerResultsMenu::MultiplayerResultsMenu()
    : MenuPanel(56.0f, 235.0f, 520.0f, 820.0f) {

    addButton(
        MenuOption::Restart, // Repetir competicion
        "Revancha", "",
        al_map_rgb(246, 168, 38),
        al_map_rgb(196, 120, 10),
        116.0f, 636.0f, 460.0f, 707.0f
    );

    addButton(
        MenuOption::Retire, // Volver a HomeMenu
        "Menu principal", "",
        al_map_rgb(120, 131, 155),
        al_map_rgb(83, 94, 119),
        116.0f, 728.0f, 460.0f, 799.0f
    );
}

void MultiplayerResultsMenu::setScores(int score1, int score2) {
    player1Score = score1;
    player2Score = score2;
}

int MultiplayerResultsMenu::getWinner() const {
    if (player1Score == player2Score) return 0;
    return player1Score > player2Score ? 1 : 2;
}

void MultiplayerResultsMenu::drawHeader() const {
    const ALLEGRO_COLOR dark = al_map_rgb(40, 52, 82);
    const ALLEGRO_COLOR muted = al_map_rgb(112, 122, 148);
    const ALLEGRO_COLOR gold = al_map_rgb(178, 126, 30);

    drawCenteredText(getTitleFont(), dark, 266.0f,
                     "Resultados");
    drawCenteredText(getSmallFont(), muted, 328.0f,
                     "Competicion terminada");
    drawSeparator(367.0f);

    const int winner = getWinner();
    const std::string message = winner == 0
        ? "Empate"
        : "Gano el jugador " + std::to_string(winner);
    drawCenteredText(getButtonFont(), gold, 400.0f, message);

    drawCenteredText(getSmallFont(), muted, 471.0f,
                     "JUGADOR 1");
    drawCenteredText(getButtonFont(), dark, 495.0f,
                     std::to_string(player1Score) + " puntos");

    drawCenteredText(getSmallFont(), muted, 548.0f,
                     "JUGADOR 2");
    drawCenteredText(getButtonFont(), dark, 572.0f,
                     std::to_string(player2Score) + " puntos");
}

void MultiplayerResultsMenu::drawFooter() const {
    // Botones de revancha y regreso al menu principal.
}
