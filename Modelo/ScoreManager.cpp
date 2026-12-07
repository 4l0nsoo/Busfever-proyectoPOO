
#include "ScoreManager.h"

#include <algorithm>
#include <cmath>

int ScoreManager::score(int color, double currentTime) {
    // Detectar combo por colores consecutivos.
    if (color == lastColor) {
        ++streak;
    } else {
        streak = 1;
        lastColor = color;
    }

    // Máximo combo x3.
    const int comboMultiplier = std::min(streak, 3);

    // Bono de velocidad entre despachos.
    double speedMultiplier = 1.0;

    if (lastTime >= 0.0) {
        const double elapsed = currentTime - lastTime;

        speedMultiplier = std::clamp(
            3.0 - 0.8 * (elapsed - 0.5),
            1.0,
            3.0
        );
    }

    // Sumar ambos multiplicadores.
    const double totalMultiplier =
        comboMultiplier + speedMultiplier;

    const int earned = static_cast<int>(
        std::round(100.0 * totalMultiplier)
    );

    points += earned;
    lastTime = currentTime;

    return earned;
}

int ScoreManager::getPoints() const {
    return points;
}

void ScoreManager::reset() {
    points = 0;
    lastColor = -1;
    streak = 0;
    lastTime = -1.0;
}
