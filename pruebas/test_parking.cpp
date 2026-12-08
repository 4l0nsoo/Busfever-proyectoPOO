/**
 * @file test_parking.cpp
 * @brief Pruebas unitarias para la clase Parking.
 *
 * @details
 * Valida la recepción de vehículos mediante clonación polimórfica (Vehicle*),
 * el límite máximo de 4 puestos de estacionamiento (isFull), la búsqueda de
 * vehículos con cupo disponible por color (findBus), el despacho de vehículos
 * llenos con actualización de puntaje en ScoreManager y la limpieza de memoria.
 *
 * -----------------------------------------------------------------------------
 * Compilación y ejecución (desde la raíz del proyecto):
 *   g++ pruebas/test_parking.cpp Modelo/Vehicle.cpp Modelo/Bus.cpp Modelo/ScoreManager.cpp Modelo/Parking.cpp -o pruebas/test_parking.exe
 *   ./pruebas/test_parking.exe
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

#include "../Modelo/Bus.h"
#include "../Modelo/Parking.h"

void testRecepcionYCapacidadMaxima() {
    Parking parking;

    // Estado inicial vacío
    assert(parking.getBuses().empty() == true);
    assert(parking.isFull() == false);

    // Agregar 4 buses (capacidad máxima del parqueadero)
    Bus b1(1, 1, "derecha", 0, 0);
    Bus b2(2, 2, "arriba", 1, 0);
    Bus b3(3, 3, "izquierda", 2, 0);
    Bus b4(4, 1, "abajo", 3, 0);

    parking.receiveBus(b1);
    parking.receiveBus(b2);
    assert(parking.isFull() == false); // Van 2 de 4

    parking.receiveBus(b3);
    parking.receiveBus(b4);
    assert(parking.getBuses().size() == 4);
    assert(parking.isFull() == true); // Llegó al límite de 4 puestos
}

void testBusquedaPorColor() {
    Parking parking;

    Bus busRojo(10, 1, "derecha", 0, 0);
    Bus busAzul(20, 2, "derecha", 1, 0);
    parking.receiveBus(busRojo);
    parking.receiveBus(busAzul);

    // Buscar un bus azul (color 2) que tenga asientos libres
    Vehicle* encontrado = parking.findBus(2);
    assert(encontrado != nullptr);
    assert(encontrado->getId() == 20);

    // Buscar un color que no está estacionado (color 3)
    assert(parking.findBus(3) == nullptr);

    // Si el bus azul se llena por completo, findBus(2) ya no debe retornarlo
    encontrado->board(encontrado->getCapacity());
    assert(encontrado->isFull() == true);
    assert(parking.findBus(2) == nullptr);
}

void testDespachoYLimpieza() {
    Parking parking;

    Bus b1(1, 1, "derecha", 0, 0);
    Bus b2(2, 2, "derecha", 1, 0);
    Bus b3(3, 3, "derecha", 2, 0);

    // Llenamos b1 y b3 antes de meterlos al parqueadero; b2 queda con cupos
    b1.board(b1.getCapacity());
    b3.board(b3.getCapacity());

    parking.receiveBus(b1);
    parking.receiveBus(b2);
    parking.receiveBus(b3);
    assert(parking.getBuses().size() == 3);

    // dispatchFullBuses despacha los llenos y actualiza el ScoreManager
    parking.dispatchFullBuses(parking.getScoreManager(), 10.0);
    assert(parking.getBuses().size() == 1);
    assert(parking.getBuses()[0]->getId() == 2);

    // clear() debe vaciar por completo el parqueadero y liberar memoria
    parking.clear();
    assert(parking.getBuses().empty() == true);
    assert(parking.isFull() == false);
}

int main() {
    std::cout << "=== INICIANDO PRUEBAS UNITARIAS: CLASE PARKING ===\n";

    testRecepcionYCapacidadMaxima();
    std::cout << "  [OK] Recepcion de buses y limite de 4 puestos (isFull).\n";

    testBusquedaPorColor();
    std::cout << "  [OK] Busqueda de vehiculos con cupo por color (findBus).\n";

    testDespachoYLimpieza();
    std::cout << "  [OK] Despacho de buses llenos con ScoreManager y limpieza (dispatchFullBuses / clear).\n";

    std::cout << "=== TODAS LAS PRUEBAS DE PARKING PASARON CORRECTAMENTE ===\n";
    return 0;
}