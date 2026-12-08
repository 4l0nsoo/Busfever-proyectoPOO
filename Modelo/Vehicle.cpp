/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos base de la clase Vehicle. Gestiona la
    inicialización de atributos comunes, los getters y setters de posición y
    dirección, la verificación de capacidad llena (isFull) y el cálculo de
    abordaje de pasajeros (board).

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
#include "Vehicle.h"

Vehicle::Vehicle(int id, int capacity, int color, const std::string& direction, int x, int y)
:id(id), capacity(capacity), color(color), direction(direction), x(x), y(y), seatsLeft(capacity) {}

// setters
void Vehicle::setx(int x){ this->x = x; }
void Vehicle::sety(int y){ this->y = y; }
void Vehicle::setDirection(const std::string& direction){ this->direction = direction; }

// getters
int Vehicle::getId() const { return id; }
int Vehicle::getCapacity() const { return capacity; }
int Vehicle::getColor() const { return color; }
const std::string& Vehicle::getDirection() const { return direction; }
int Vehicle::getX() const { return x; }
int Vehicle::getY() const { return y; }
int Vehicle::getSeatsLeft() const { return seatsLeft; }

// Verifica la disponibilidad de asientos
bool Vehicle::isFull() const {
    return seatsLeft == 0;
}

// Sube hasta n pasajeros y retorna los que quedaron por fuera
int Vehicle::board(int n){
    if(n<=seatsLeft){
        seatsLeft-=n;
        return 0;
    }
    int sobrantes= n-seatsLeft;
    seatsLeft=0;
    return sobrantes;
}