#pragma once

#include "MenuPanel.h"

// Muestra los puntos de ambos jugadores y el ganador.
class MultiplayerResultsMenu : public MenuPanel {
private:
    int player1Score = 0;
    int player2Score = 0;

protected:
    void drawHeader() const override;
    void drawFooter() const override;

public:
    MultiplayerResultsMenu();

    void setScores(int score1, int score2);
    int getWinner() const; // 0: empate; 1 o 2: jugador ganador
};
