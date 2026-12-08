/**
 * @file test_bus.cpp
 * @brief Pruebas unitarias para la clase Bus (y su herencia desde Vehicle).
 *
 * @details
 * Verifica la inicialización de los atributos del bus (capacidad fija de 40),
 * su longitud en el tablero (getLength() == 3), su clonación polimórfica
 * (clone()), el embarque de pasajeros (board() e isFull()) y la actualización
 * de posición y dirección (setx, sety, setDirection).
 *
 * -----------------------------------------------------------------------------
 * Compilación y ejecución (desde la raíz del proyecto):
 *   g++ pruebas/test_bus.cpp Modelo/Vehicle.cpp Modelo/Bus.cpp -o pruebas/test_bus.exe
 *   ./pruebas/test_bus.exe
 * -----------------------------------------------------------------------------
 *
 * Información del Curso y Autores:
 * Proyecto: Bus Fever Party
 * Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
 * Universidad del Valle
 *
 * @author Santiago Caicedo Cabrera (202617249), Gabriela Castaño Castillo (202617194),
 *         Luis Felipe Mosquera Machado (202617429), Alonso Javier Diaz Véliz (202616775),
 *         Jesús Rodrigo Arango Arias (202619236)
 * @email santiago.caicedo.cabrera@correounivalle.edu.co,
 *        gabriela.castano@correounivalle.edu.co,
 *        luis.felipe.mosquera@correounivalle.edu.co,
 *        alonso.diaz@correounivalle.edu.co,
 *        arango.jesus@correounivalle.edu.co
 * @date 8 de diciembre de 2026
 *
 * Este es un proyecto del curso FPOO de la Universidad del Valle,
 * desarrollado con fines académicos. Puede ser utilizado con fines
 * académicos dando los créditos de la autoría.
 */

#include <iostream>
#include <cassert>
#include <memory>
#include "../Modelo/Bus.h"

void testDatosYLargo() {
    Bus b(1, 2, "derecha", 0, 0);
    assert(b.getId() == 1);
    assert(b.getColor() == 2);
    assert(b.getSeatsLeft() == 40);
    assert(b.isFull() == false);

    // El bus grande siempre ocupa 3 celdas de largo
    assert(b.getLength() == 3);
}

void testSubirPasajeros() {
    Bus b(1, 2, "derecha", 0, 0);

    assert(b.board(25) == 0);
    assert(b.getSeatsLeft() == 15);
    assert(b.isFull() == false);

    // Suben 15 y sobran 5 de un grupo de 20
    assert(b.board(20) == 5);
    assert(b.getSeatsLeft() == 0);
    assert(b.isFull() == true);
}

void testMovimientosYClonacion() {
    Bus b(1, 2, "derecha", 0, 0);
    assert(b.getX() == 0);
    assert(b.getY() == 0);

    b.setx(3);
    b.sety(4);
    assert(b.getX() == 3);
    assert(b.getY() == 4);

    b.setDirection("arriba");
    assert(b.getDirection() == "arriba");

    std::unique_ptr<Vehicle> copia(b.clone());
    assert(copia->getId() == 1);
    assert(copia->getColor() == 2);
    assert(copia->getLength() == 3);
    assert(copia->getX() == 3);
    assert(copia->getY() == 4);
    assert(copia->getDirection() == "arriba");
}

int main() {
    std::cout << "=== INICIANDO PRUEBAS UNITARIAS: CLASE BUS ===\n";

    testDatosYLargo();
    std::cout << "  [OK] Datos del bus y largo fijo (3 celdas).\n";

    testSubirPasajeros();
    std::cout << "  [OK] Subir pasajeros (board) y bus lleno (40 asientos).\n";

    testMovimientosYClonacion();
    std::cout << "  [OK] Movimientos (setx, sety, setDirection) y clone().\n";

    std::cout << "=== TODAS LAS PRUEBAS DE BUS PASARON CORRECTAMENTE ===\n";
    return 0;
}