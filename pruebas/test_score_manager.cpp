
#include "../Modelo/ScoreManager.h"

#include <cassert>
#include <iostream>

void testInitialState() {
    ScoreManager score;

    assert(score.getPoints() == 0);
}

void testFirstDispatch() {
    ScoreManager score;

    // Primer bus: combo x1 + velocidad x1.
    assert(score.score(1, 10.0) == 200);
    assert(score.getPoints() == 200);
}

void testColorCombo() {
    ScoreManager score;

    // Tres buses azules despachados rápidamente.
    assert(score.score(1, 10.0) == 200);
    assert(score.score(1, 10.4) == 500);
    assert(score.score(1, 10.8) == 600);

    // El combo llega a x3.
    assert(score.getPoints() == 1300);

    // Cuarto bus: el combo permanece en x3.
    assert(score.score(1, 11.2) == 600);
    assert(score.getPoints() == 1900);
}

void testDifferentColors() {
    ScoreManager score;

    assert(score.score(1, 10.0) == 200);
    assert(score.score(1, 10.4) == 500);

    // Cambiar de azul a rojo reinicia el combo.
    // Velocidad x3 + combo x1 = 400 puntos.
    assert(score.score(2, 10.8) == 400);

    assert(score.getPoints() == 1100);
}

void testSpeedMultiplier() {
    ScoreManager score;

    assert(score.score(1, 10.0) == 200);

    // Dos segundos después:
    // velocidad x1.8 + combo x2 = 380.
    assert(score.score(1, 12.0) == 380);

    // Más de tres segundos:
    // velocidad x1 + combo x3 = 400.
    assert(score.score(1, 16.0) == 400);

    assert(score.getPoints() == 980);
}

void testSpeedBoundaries() {
    ScoreManager score;

    assert(score.score(1, 10.0) == 200);

    // Exactamente 0.5 segundos: velocidad x3.
    assert(score.score(1, 10.5) == 500);

    // Exactamente 3 segundos: velocidad x1.
    assert(score.score(1, 13.5) == 400);

    assert(score.getPoints() == 1100);
}

void testReset() {
    ScoreManager score;

    score.score(1, 10.0);
    score.score(1, 10.4);

    assert(score.getPoints() == 700);

    score.reset();

    assert(score.getPoints() == 0);

    // Debe comenzar sin combo ni bono temporal previo.
    assert(score.score(2, 100.0) == 200);
    assert(score.getPoints() == 200);
}

int main() {
    testInitialState();
    testFirstDispatch();
    testColorCombo();
    testDifferentColors();
    testSpeedMultiplier();
    testSpeedBoundaries();
    testReset();

    std::cout << "Todas las pruebas de ScoreManager pasaron.\n";

    return 0;
}
