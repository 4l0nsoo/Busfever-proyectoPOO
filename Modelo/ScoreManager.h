#pragma once

class ScoreManager {
private:
    int points = 0;       // Acumulador de puntos
    int lastColor = -1;    // Último color despachado
    int streak = 0;        // Cantidad consecutiva del mismo color
    double lastTime = -1;  // Instante del último despacho

public:
    int score(int color, double currentTime);
    int getPoints() const;
    void reset();
};