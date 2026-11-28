/**
 * @file test_bus.cpp
 * @brief Pruebas unitarias para la clase Bus.
 *
 * @details
 * Verifica los datos del bus, el largo según la capacidad (getLength) y el
 * embarque de pasajeros (board), incluyendo cuando el bus se llena (isFull).
 *
 * -----------------------------------------------------------------------------
 * Compilación y ejecución:
 *   g++ pruebas/test_bus.cpp Modelo/Bus.cpp Modelo/Vehicle.cpp -o pruebas/test_bus.exe
 *   ./pruebas/test_bus.exe
 * -----------------------------------------------------------------------------
 */

#include <iostream>
#include <cassert>
#include "../Modelo/Bus.h"

void testDatosYLargo() {
    Bus b(1, 16, 2, "derecha", 0, 0);
    assert(b.getId() == 1);
    assert(b.getColor() == 2);
    assert(b.getSeatsLeft() == 16);
    assert(b.isFull() == false);

    // el largo depende de la capacidad
    assert(b.getLength() == 1);
    assert(Bus(2, 24, 1, "arriba", 0, 0).getLength() == 2);
    assert(Bus(3, 40, 1, "arriba", 0, 0).getLength() == 3);
}

void testSubirPasajeros() {
    Bus b(1, 16, 2, "derecha", 0, 0);

    assert(b.board(10) == 0);
    assert(b.getSeatsLeft() == 6);

    // suben 6 y sobran 4
    assert(b.board(10) == 4);
    assert(b.isFull() == true);
}

void testMovimientos() {
    Bus b(1, 16, 2, "derecha", 0, 0);
    assert(b.getX() == 0);
    assert(b.getY() == 0);

    b.setx(3);
    b.sety(4);
    assert(b.getX() == 3);
    assert(b.getY() == 4);

    b.setDirection("arriba");
    assert(b.getDirection() == "arriba");
}

int main() {
    
    std::cout << "=== INICIANDO PRUEBAS UNITARIAS: CLASE BUS ===\n";

    testDatosYLargo();
    std::cout << "  [OK] Datos del bus y largo segun la capacidad.\n";

    testSubirPasajeros();
    std::cout << "  [OK] Subir pasajeros (board) y bus lleno.\n";

    testMovimientos();
    std::cout << "  [OK] Movimientos (setx, sety, setDirection).\n";

    std::cout << "=== TODAS LAS PRUEBAS DE BUS PASARON CORRECTAMENTE ===\n";
    return 0;
}