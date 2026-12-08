/**
 * @file test_controller.cpp
 * @brief Pruebas unitarias para la clase Controller: comandos, carga de niveles y dificultad.
 *
 * @details
 * Verifica comandos válidos e inválidos (processCommand), el rechazo cuando el
 * parqueadero está lleno o un vehículo está bloqueado, la carga de archivos de
 * nivel (TextLevelLoader / loadLevel) y la selección de dificultad (LevelCatalog).
 * Debe ejecutarse desde la raíz del proyecto para encontrar los archivos nivel*.txt.
 *
 * -----------------------------------------------------------------------------
 * Compilación y ejecución (desde la raíz del proyecto):
 *   g++ -std=c++17 pruebas/test_controller.cpp Controlador/Controller.cpp Controlador/TextLevelLoader.cpp Controlador/LevelCatalog.cpp Modelo/Vehicle.cpp Modelo/Car.cpp Modelo/Van.cpp Modelo/Bus.cpp Modelo/Passager.cpp Modelo/Queue.cpp Modelo/ScoreManager.cpp Modelo/Parking.cpp Modelo/Traffic.cpp Modelo/WaitingRoom.cpp -o pruebas/test_controller.exe
 *   ./pruebas/test_controller.exe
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
#include <fstream>
#include <cstdio>
#include <cassert>
#include <stdexcept>
#include "../Controlador/Controller.h"

void testComandosValidos() {
    Traffic traffic(6, 6);
    Parking parking;
    Queue queue;
    WaitingRoom room(parking, queue);
    Controller controller(traffic, parking, room, queue);

    traffic.addBus(Bus(1, 1, "derecha", 0, 0));

    // El bus 1 tiene el camino libre, entonces sale al parqueadero
    assert(controller.processCommand("1") == true);
    assert(traffic.getBus(1) == nullptr);
    assert(parking.getBuses().size() == 1);
}

void testComandosInvalidos() {
    Traffic traffic(6, 6);
    Parking parking;
    Queue queue;
    WaitingRoom room(parking, queue);
    Controller controller(traffic, parking, room, queue);

    traffic.addBus(Bus(1, 1, "derecha", 0, 0));

    // Texto que no es un número
    assert(controller.processCommand("abc") == false);
    assert(controller.processCommand("") == false);
    assert(controller.processCommand("1x") == false);

    // Número demasiado grande y vehículo que no existe
    assert(controller.processCommand("99999999999") == false);
    assert(controller.processCommand("99") == false);

    // Nada de lo anterior debe mover el bus
    assert(traffic.getBus(1) != nullptr);
    assert(parking.getBuses().empty() == true);

    // Bus bloqueado: el bus 2 (x=0..2, y=2) es bloqueado por el bus 3 (x=3..5, y=2)
    traffic.addBus(Bus(2, 2, "derecha", 0, 2));
    traffic.addBus(Bus(3, 3, "derecha", 3, 2));
    assert(controller.processCommand("2") == false);
    assert(traffic.getBus(2) != nullptr);
}

void testParqueaderoLleno() {
    Traffic traffic(6, 6);
    Parking parking;
    Queue queue;
    WaitingRoom room(parking, queue);
    Controller controller(traffic, parking, room, queue);

    // Se llenan los 4 puestos del parqueadero
    for (int i = 10; i < 14; i++) {
        Bus estacionado(i, 1, "derecha", 0, 0);
        parking.receiveBus(estacionado);
    }
    assert(parking.isFull() == true);

    // Aunque el bus 1 pueda salir, ya no hay puesto disponible
    traffic.addBus(Bus(1, 2, "derecha", 0, 5));
    assert(controller.processCommand("1") == false);
    assert(traffic.getBus(1) != nullptr);
}

void testCargaDeArchivos() {
    Traffic traffic;
    Parking parking;
    Queue queue;
    WaitingRoom room(parking, queue);
    Controller controller(traffic, parking, room, queue);

    // Nivel 1 con el cargador: 34 vehículos y 42 grupos de pasajeros
    TextLevelLoader loader;
    loader.load("nivel1_facil.txt", traffic, queue);
    assert(traffic.getBusCount() == 34);
    assert(queue.getPassengers().size() == 42);

    // Con el controlador también se llena la sala de espera
    controller.loadLevel("nivel1_facil.txt");
    assert(traffic.getBusCount() == 34);
    assert(room.getPeopleCount() == WaitingRoom::CAPACITY);
    assert(parking.getBuses().empty() == true);

    // Archivo que no existe
    bool lanzo = false;
    try {
        controller.loadLevel("no_existe.txt");
    } catch (const std::runtime_error&) {
        lanzo = true;
    }
    assert(lanzo == true);

    // Archivo con cantidad inconsistente de vehículos (declara 2 y trae 1)
    std::ofstream malo("nivel_malo_prueba.txt");
    malo << "TABLERO 4 4\n";
    malo << "PASAJEROS 1\n";
    malo << "1 5\n";
    malo << "BUSES 2\n";
    malo << "CAR 1 0 0 derecha 1\n";
    malo.close();

    lanzo = false;
    try {
        loader.load("nivel_malo_prueba.txt", traffic, queue);
    } catch (const std::runtime_error&) {
        lanzo = true;
    }
    assert(lanzo == true);
    std::remove("nivel_malo_prueba.txt");
}

void testSeleccionDeDificultad() {
    // Archivo, nombre y número de cada nivel
    assert(LevelCatalog::getFilePath(Difficulty::Easy) == "nivel1_facil.txt");
    assert(LevelCatalog::getFilePath(Difficulty::Normal) == "nivel2_normal.txt");
    assert(LevelCatalog::getFilePath(Difficulty::Hard) == "nivel3_dificil.txt");
    assert(LevelCatalog::getName(Difficulty::Normal) == "Normal");
    assert(LevelCatalog::getNumber(Difficulty::Hard) == 3);

    // Números válidos e inválidos
    Difficulty d = Difficulty::Easy;
    assert(LevelCatalog::fromNumber(2, d) == true);
    assert(d == Difficulty::Normal);
    assert(LevelCatalog::fromNumber(7, d) == false);
    assert(LevelCatalog::fromNumber(0, d) == false);
    assert(d == Difficulty::Normal);

    // El controlador recuerda la dificultad cargada
    Traffic traffic;
    Parking parking;
    Queue queue;
    WaitingRoom room(parking, queue);
    Controller controller(traffic, parking, room, queue);

    assert(controller.getCurrentDifficulty() == Difficulty::Easy);
    controller.loadLevel(Difficulty::Hard);
    assert(controller.getCurrentDifficulty() == Difficulty::Hard);
    assert(traffic.getBusCount() > 0);
}

int main() {
    std::cout << "=== INICIANDO PRUEBAS UNITARIAS: CONTROLADOR ===\n";

    testComandosValidos();
    std::cout << "  [OK] Comando valido (el bus sale al parqueadero).\n";

    testComandosInvalidos();
    std::cout << "  [OK] Comandos invalidos (texto, vacio, no existe, bloqueado).\n";

    testParqueaderoLleno();
    std::cout << "  [OK] Comando rechazado con el parqueadero lleno.\n";

    testCargaDeArchivos();
    std::cout << "  [OK] Carga de niveles y archivos con error.\n";

    testSeleccionDeDificultad();
    std::cout << "  [OK] Seleccion de dificultad (LevelCatalog y loadLevel).\n";

    std::cout << "=== TODAS LAS PRUEBAS DEL CONTROLADOR PASARON CORRECTAMENTE ===\n";
    return 0;
}