/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase LeaderboardMenu. Contiene la
    lógica de selección de pestañas por dificultad y el renderizado tabular
    de los 5 mejores puntajes obtenidos desde el modelo Leaderboard.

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

#include "LeaderboardMenu.h"

#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <algorithm>
#include <string>

LeaderboardMenu::LeaderboardMenu(
    const Leaderboard& leaderboard
)
    : MenuPanel(40, 175, 536, 910),
      leaderboard(leaderboard) {

    const MenuOption options[] = {
        MenuOption::Level1,
        MenuOption::Level2,
        MenuOption::Level3
    };

    const std::string labels[] = {
        "Facil", "Normal", "Dificil"
    };

    const ALLEGRO_COLOR faces[] = {
        al_map_rgb(67, 184, 90),
        al_map_rgb(246, 168, 38),
        al_map_rgb(234, 75, 67)
    };

    const ALLEGRO_COLOR sides[] = {
        al_map_rgb(42, 133, 64),
        al_map_rgb(196, 120, 10),
        al_map_rgb(172, 49, 45)
    };

    // Tres botones horizontales.
    for (int i = 0; i < 3; ++i) {
        float left = 64.0f + i * 152.0f;

        addButton(
            options[i],
            labels[i],
            "",
            faces[i],
            sides[i],
            left,
            340,
            left + 144,
            394
        );
    }

    // Regresar a HomeMenu.
    addButton(
        MenuOption::Retire,
        "Volver",
        "",
        al_map_rgb(112, 125, 157),
        al_map_rgb(75, 87, 120),
        178, 810,
        398, 866
    );
}

void LeaderboardMenu::setLevel(int level) {
    if (level >= 1 && level <= 3) {
        selectedLevel = level;
    }
}

int LeaderboardMenu::getLevel() const {
    return selectedLevel;
}

void LeaderboardMenu::drawHeader() const {
    const ALLEGRO_COLOR dark =
        al_map_rgb(40, 52, 82);

    drawCenteredText(
        getTitleFont(),
        dark,
        210,
        "Leaderboard"
    );

    drawCenteredText(
        getSmallFont(),
        al_map_rgb(110, 120, 150),
        274,
        "Mejores puntuaciones"
    );

    drawSeparator(313);

    // Resaltar la dificultad seleccionada.
    const float tabLeft =
        64.0f + (selectedLevel - 1) * 152.0f;

    al_draw_rounded_rectangle(
        tabLeft - 3,
        337,
        tabLeft + 147,
        397,
        10, 10,
        dark,
        3
    );

    const std::string difficultyNames[] = {
        "Facil", "Normal", "Dificil"
    };

    drawCenteredText(
        getButtonFont(),
        dark,
        411,
        difficultyNames[selectedLevel - 1]
    );

    const ALLEGRO_COLOR gray =
        al_map_rgb(105, 115, 140);

    // Encabezado de la tabla.
    al_draw_text(
        getSmallFont(), gray,
        91, 469,
        0, "#"
    );

    al_draw_text(
        getSmallFont(), gray,
        158, 469,
        0, "NOMBRE"
    );

    al_draw_text(
        getSmallFont(), gray,
        475, 469,
        ALLEGRO_ALIGN_RIGHT,
        "PUNTOS"
    );

    al_draw_line(
        82, 503, 494, 503,
        al_map_rgb(210, 216, 230),
        2
    );

    // Consultar solamente el nivel seleccionado.
    auto scores =
        leaderboard.getScoresByLevel(selectedLevel);

    const int count = std::min(
        static_cast<int>(scores.size()), 5
    );

    if (count == 0) {
        drawCenteredText(
            getSmallFont(),
            gray,
            595,
            "Todavia no hay records"
        );
        return;
    }

    // Mostrar los cinco mejores.
    for (int i = 0; i < count; ++i) {
        const float y = 522.0f + i * 55.0f;

        if (i % 2 == 0) {
            al_draw_filled_rounded_rectangle(
                79, y - 5,
                497, y + 38,
                6, 6,
                al_map_rgb(229, 233, 245)
            );
        }

        const ALLEGRO_COLOR color =
            (i == 0)
            ? al_map_rgb(174, 126, 30)
            : dark;

        al_draw_text(
            getSmallFont(), color,
            91, y,
            0,
            std::to_string(i + 1).c_str()
        );

        al_draw_text(
            getSmallFont(), dark,
            158, y,
            0,
            scores[i].name.c_str()
        );

        const std::string points =
            std::to_string(scores[i].points);

        al_draw_text(
            getSmallFont(), dark,
            475, y,
            ALLEGRO_ALIGN_RIGHT,
            points.c_str()
        );
    }
}

void LeaderboardMenu::drawFooter() const {
    drawCenteredText(
        getSmallFont(),
        al_map_rgb(130, 140, 165),
        883,
        "Top 5 por dificultad"
    );
}
