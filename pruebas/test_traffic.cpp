/**
 * @file test_traffic.cpp
 * @brief Pruebas unitarias para la clase Traffic.
 *
 * -----------------------------------------------------------------------------
 * Compilación y ejecución (desde la raíz del proyecto):
 *   g++ pruebas/test_traffic.cpp Modelo/Vehicle.cpp Modelo/Bus.cpp Modelo/Traffic.cpp -o pruebas/test_traffic.exe
 *   ./pruebas/test_traffic.exe
 * -----------------------------------------------------------------------------
 */

#include <iostream>
#include <cassert>
#include <stdexcept>
#include "../Modelo/Bus.h"
#include "../Modelo/Traffic.h"

void testInicializacionYReinicioTablero() {
    // Tablero válido de 6x6
    Traffic traffic(6, 6);
    assert(traffic.getBusCount() == 0);
    assert(traffic.getGrid().size() == 6);
    assert(traffic.getGrid()[0].size() == 6);

    // Dimensiones inválidas deben dar std::invalid_argument
    bool lanzoExcepcion = false;
    try {
        Traffic invalido(0, 5);
    } catch (const std::invalid_argument&) {
        lanzoExcepcion = true;
    }
    assert(lanzoExcepcion == true);

    // Reinicio del tablero con initializeBoard debe limpiar buses clonados y celdas
    Bus b1(1, 1, "derecha", 0, 0);
    assert(traffic.addBus(b1) == true);
    assert(traffic.getBusCount() == 1);

    traffic.initializeBoard(4, 4);
    assert(traffic.getBusCount() == 0);
    assert(traffic.getGrid().size() == 4);
    assert(traffic.getGrid()[0].size() == 4);
    assert(traffic.getGrid()[0][0] == 0);
}

void testInsercionYValidaciones() {
    Traffic traffic(6, 6);

    // Bus 1 en (1, 2) mirando a la "derecha"
    Bus b1(1, 1, "derecha", 1, 2);
    const int len = b1.getLength();
    assert(traffic.addBus(b1) == true);
    assert(traffic.getBusCount() == 1);
    for (int i = 0; i < len; ++i) {
        assert(traffic.getGrid()[2][1 + i] == 1);
    }

    // Verificar recuperación polimórfica mediante Vehicle*
    Vehicle* recuperado = traffic.getBus(1);
    assert(recuperado != nullptr);
    assert(recuperado->getId() == 1);
    assert(recuperado->getDirection() == "derecha");
    assert(traffic.getBuses().size() == 1);
    assert(traffic.getBuses()[0]->getId() == 1);

    // Error 1: ID duplicado
    Bus bDuplicado(1, 2, "arriba", 0, 0);
    assert(traffic.addBus(bDuplicado) == false);

    // Error 2: Cruce con celdas ya ocupadas por Bus 1 en (2,2)
    Bus bChoca(2, 2, "arriba", 2, 2);
    assert(traffic.addBus(bChoca) == false);

    // Error 3: Bus que se sale del borde del tablero (inicia en x=5 hacia la derecha con longitud >= 2)
    Bus bFuera(3, 3, "derecha", 5, 0);
    assert(traffic.addBus(bFuera) == false);

    // Error 4: Dirección inválida
    Bus bDirInvalida(4, 1, "diagonal", 0, 0);
    assert(traffic.addBus(bDirInvalida) == false);
}

void testSalidaLibreYRemocion() {
    Traffic traffic(8, 8);

    // Escenario:
    // Bus 1 en (1, 1) mirando a la "derecha"
    // Bus 2 en (5, 0) mirando "arriba" -> BLOQUEA a Bus 1 en la fila y=1
    Bus b1(1, 1, "derecha", 1, 1);
    Bus b2(2, 2, "arriba", 5, 0);

    assert(traffic.addBus(b1) == true);
    assert(traffic.addBus(b2) == true);

    // Bus 1 no puede salir porque Bus 2 está en su camino en (5,1)
    assert(traffic.canExit(b1) == false);

    // Bus 2 sí tiene el camino libre hacia arriba
    assert(traffic.canExit(b2) == true);

    // Remover Bus 2 del tablero (libera memoria del Vehicle* y celdas)
    assert(traffic.removeBus(2) == true);
    assert(traffic.getBusCount() == 1);
    assert(traffic.getBus(2) == nullptr);
    assert(traffic.getGrid()[1][5] == 0); // La celda (5,1) quedó libre

    // Ahora Bus 1 sí puede salir hacia la derecha
    assert(traffic.canExit(b1) == true);
}

int main() {
    std::cout << "=== INICIANDO PRUEBAS UNITARIAS: CLASE TRAFFIC ===\n";

    testInicializacionYReinicioTablero();
    std::cout << "  [OK] Inicializacion, reinicio y excepcion por dimensiones invalidas.\n";

    testInsercionYValidaciones();
    std::cout << "  [OK] Insercion de vehiculos, recuperacion polimorfica y control de colisiones.\n";

    testSalidaLibreYRemocion();
    std::cout << "  [OK] Verificacion de salida libre (canExit) y liberacion de celdas (removeBus).\n";

    std::cout << "=== TODAS LAS PRUEBAS DE TRAFFIC PASARON CORRECTAMENTE ===\n";
    return 0;
}