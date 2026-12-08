/**
 * @file test_waitingroom.cpp
 * @brief Pruebas unitarias para la clase WaitingRoom.
 *
 * @details
 * Verifica el límite de capacidad máxima de la fila rotatoria (CAPACITY = 120),
 * la transferencia de pasajeros desde Queue, el embarque parcial y completo
 * hacia vehículos compatibles, el despacho automático de vehículos llenos con
 * ScoreManager y la reposición desde la fila estática.
 *
 * -----------------------------------------------------------------------------
 * Compilación y ejecución (desde la raíz del proyecto):
 *   g++ pruebas/test_waitingroom.cpp Modelo/Passager.cpp Modelo/Queue.cpp Modelo/Vehicle.cpp Modelo/Bus.cpp Modelo/ScoreManager.cpp Modelo/Parking.cpp Modelo/WaitingRoom.cpp -o pruebas/test_waitingroom.exe
 *   ./pruebas/test_waitingroom.exe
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
#include "../Modelo/Queue.h"
#include "../Modelo/Bus.h"
#include "../Modelo/Parking.h"
#include "../Modelo/WaitingRoom.h"

void testCapacidadMaximaFilaRotatoria() {
    Parking parking;
    Queue queue;
    WaitingRoom room(parking, queue);

    // Estado inicial vacío
    assert(room.bothRowsEmpty() == true);
    assert(room.getPeopleCount() == 0);

    // Entran 150 personas a la fila estática
    queue.add(Passager(1, 50));
    queue.add(Passager(2, 50));
    queue.add(Passager(3, 50));

    room.fillFromQueue();

    // En la sala deben entrar máximo 120 personas
    assert(room.getPeopleCount() == WaitingRoom::CAPACITY);
    assert(room.getPeopleCount() == 120);

    // Los grupos en la sala deben ser [50, 50, 20]
    assert(room.getSeats().size() == 3);
    assert(room.getSeats()[2].getGroupAmount() == 20);

    // En la cola estática deben quedar las 30 personas que no cupieron
    assert(queue.emptyFila() == false);
    assert(queue.getPassengers().size() == 1);
    assert(queue.getPassengers()[0].getGroupAmount() == 30);

    // Probar clear() de la sala
    room.clear();
    assert(room.getPeopleCount() == 0);
    assert(room.getSeats().empty() == true);
}

void testEmbarqueParcialYDespachoDeBusLleno() {
    Parking parking;
    Queue queue;
    WaitingRoom room(parking, queue);

    Bus busAzul(1, 2, "derecha", 0, 0);
    const int cap = busAzul.getCapacity();
    const int sobrantesAzules = 4;

    // 10 Rojos (1), (cap + 4) Azules (2), 15 Rojos (1)
    queue.add(Passager(1, 10));
    queue.add(Passager(2, cap + sobrantesAzules));
    queue.add(Passager(1, 15));
    room.fillFromQueue();

    // Sin buses estacionados, nadie puede abordar
    assert(room.someoneCanBoard() == false);

    // Llega el bus Azul (color 2)
    parking.receiveBus(busAzul);
    assert(room.someoneCanBoard() == true);

    // Despachar pasajeros compatibles con la nueva firma de freePassager
    room.freePassager(parking, parking.getScoreManager(), 5.0);

    // El bus azul se llenó y debió ser despachado del parqueadero
    assert(parking.getBuses().empty() == true);

    // De los azules subieron 'cap' -> quedan 4 azules + 10 rojos + 15 rojos = 29
    assert(room.getPeopleCount() == 10 + sobrantesAzules + 15);
    assert(room.getSeats()[1].getColor() == 2);
    assert(room.getSeats()[1].getGroupAmount() == sobrantesAzules);
}

void testEmbarqueCompletoYReposicionDesdeQueue() {
    Parking parking;
    Queue queue;
    WaitingRoom room(parking, queue);

    Bus busRojo(2, 1, "derecha", 0, 0);
    const int cap = busRojo.getCapacity();

    // Se llena la sala al tope (120 rojos) y 20 rojos esperando en Queue
    queue.add(Passager(1, 120));
    queue.add(Passager(1, 20));
    room.fillFromQueue();

    assert(room.getPeopleCount() == 120);
    assert(queue.getPassengers()[0].getGroupAmount() == 20);

    // Llega el bus Rojo (color 1)
    parking.receiveBus(busRojo);

    // Suben 'cap' rojos al bus (se llena y se va), y entran los 20 rojos que esperaban en Queue
    room.freePassager(parking, parking.getScoreManager(), 10.0);

    assert(parking.getBuses().empty() == true);        // Bus despachado
    assert(queue.emptyFila() == true);                 // Queue ya se vació
    assert(room.getPeopleCount() == 120 - cap + 20);   // Reposición automática verificada
}

int main() {
    std::cout << "=== INICIANDO PRUEBAS UNITARIAS: CLASE WAITINGROOM ===\n";

    testCapacidadMaximaFilaRotatoria();
    std::cout << "  [OK] Capacidad maxima (120) y llenado desde Queue.\n";

    testEmbarqueParcialYDespachoDeBusLleno();
    std::cout << "  [OK] Embarque parcial, division de grupo y despacho de bus lleno.\n";

    testEmbarqueCompletoYReposicionDesdeQueue();
    std::cout << "  [OK] Reposicion automatica de pasajeros desde Queue tras embarque.\n";

    std::cout << "=== TODAS LAS PRUEBAS DE WAITINGROOM PASARON CORRECTAMENTE ===\n";
    return 0;
}