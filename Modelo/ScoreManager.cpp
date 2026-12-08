/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase ScoreManager. Contiene el
    algoritmo de cálculo de puntaje basado en multiplicadores de racha por
    color consecutivo y bonificación por velocidad entre despachos, así como
    la consulta y el reinicio de puntos.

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
