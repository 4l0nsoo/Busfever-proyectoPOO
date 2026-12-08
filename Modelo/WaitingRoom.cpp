/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase WaitingRoom. Gestiona la
    transferencia de pasajeros desde la fila estática hasta el tope de 120
    personas, el embarque parcial o completo hacia vehículos compatibles,
    el despacho automático de vehículos llenos y la verificación de estado.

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
#include "WaitingRoom.h"

void WaitingRoom::freePassager(
    Parking& slots,
    ScoreManager& scoreManager,
    double currentTime
) {
    size_t i = 0;

    while (i < seats.size()) {
        const int color = seats[i].getColor();

        Vehicle* bus = slots.findBus(color);

        if (bus == nullptr) {
            ++i;
            continue;
        }

        // Un vehículo lleno debe abandonar el parqueadero.
        if (bus->isFull()) {
            slots.dispatchFullBuses(scoreManager, currentTime);
            i = 0;
            continue;
        }

        // Registrar cuántos pasajeros había antes.
        const int before = getPeopleCount();

        // Intentar embarcar pasajeros del color del vehículo.
        fillBus(*bus);

        const bool boarded = getPeopleCount() < before;

        // Retirar vehículos que hayan completado su capacidad.
        if (bus->isFull()) {
            slots.dispatchFullBuses(scoreManager, currentTime);
        }

        if (boarded) {
            fillFromQueue();
            i = 0;
        } else {
            ++i;
        }
    }

    fillFromQueue();
}


void WaitingRoom::fillBus(Vehicle& bus) {
    size_t i = 0;

    while (i < seats.size() && !bus.isFull()) {
        Passager& p = seats[i];

        if (p.getColor() != bus.getColor()) {
            ++i;
            continue;
        }

        const int before = p.getGroupAmount();
        const int remaining = bus.board(before);
        const int boarded = before - remaining;

        if (boarded <= 0) {
            ++i;
            continue;
        }

        if (remaining == 0) {
            seats.erase(seats.begin() + i);
        } else {
            p.split(boarded);
            ++i;
        }
    }
}

void WaitingRoom::clear() {
    // Borra todos los grupos de la fila rotatoria.
    // Ej: seats pasa de [rojo 16, azul 8] a [].
    seats.clear();
}

void WaitingRoom::fillFromQueue() {
    // Cupos libres = capacidad menos las personas que ya están.
    // Ej: 120 - 24 = 96 cupos libres.
    int freeSpace = CAPACITY - getPeopleCount();

    // Mientras quede cupo y haya personas en la fila estática, se sigue llenando.
    // Ej: se detiene al llegar a 120 personas o cuando la fila estática se vacía.
    while (freeSpace > 0 && !queue.emptyFila()) {
        // Saca del frente de la fila estática las personas que quepan.
        // Ej: con 10 cupos y primer grupo rojo 16, sale rojo 10 (quedan 6 en la fila).
        Passager group = queue.takeFront(freeSpace);

        // Agrega el grupo al final de la fila rotatoria.
        // Ej: seats pasa de [azul 8] a [azul 8, rojo 10].
        seats.push_back(group);

        // Descuenta los cupos que ocupó el grupo.
        // Ej: 10 cupos - 10 personas = 0 cupos libres.
        freeSpace -= group.getGroupAmount();
    }
}

int WaitingRoom::getPeopleCount() const {
    // Acumulador de personas.
    // Ej: empieza en 0.
    int total = 0;

    // Suma la cantidad de personas de cada grupo.
    // Ej: [rojo 16, azul 8] -> 16 + 8 = 24.
    for (const Passager& group : seats) {
        total += group.getGroupAmount();
    }

    // Retorna el total de personas.
    // Ej: 24.
    return total;
}

const std::vector<Passager>& WaitingRoom::getSeats() const {
    // Retorna los grupos por referencia constante: se pueden leer pero no cambiar.
    // Ej: la Vista los recorre para dibujarlos en la glorieta.
    return seats;
}

bool WaitingRoom::bothRowsEmpty() const {
    return seats.empty() && queue.emptyFila(); //Se requiere de el desarrollo de emptyFila para el cumplimiento de la verificacion
}

bool WaitingRoom::someoneCanBoard() const {
    for (const Passager& p : seats){
        if (parking.findBus(p.getColor()) !=nullptr){
            return true;
        }
    }
    return false; //Nadie puede abordar si no hay bus de su color 
    //return seats.empty() && queue.emptyFila();
}