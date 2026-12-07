#pragma once

#include "MenuPanel.h"
#include <string>

// Pantalla intermedia entre el turno del jugador 1 y el del jugador 2.
class NextPlayerMenu : public MenuPanel {
private:
    int player1Score = 0;
    std::string levelName;

protected:
    void drawHeader() const override;
    void drawFooter() const override;

public:
    NextPlayerMenu();

    void setPlayer1Score(int score);
    void setLevelName(const std::string& name);
};
