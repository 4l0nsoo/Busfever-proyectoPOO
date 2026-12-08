/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase Parking. Gestiona la recepción
    de vehículos mediante clonación polimórfica, la búsqueda por color, el
    despacho de vehículos llenos con actualización de puntaje en ScoreManager
    y la liberación de memoria dinámica al limpiar o destruir el parqueadero.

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
#include "Parking.h"

Parking::~Parking(){
    clear(); //Se libera los vehiculos que estan a cargo de parking
}
void Parking::dispatch(int b) {
    delete places[b]; // Libera la memoria del bus despachado
    places.erase(places.begin() + b);
}

void Parking::dispatchFullBuses(ScoreManager& scoreManager,
    double currentTime) {
    for (int i = static_cast<int>(places.size()) - 1; i >= 0; --i) {
        if (places[i]->isFull()) {
            scoreManager.score(places[i]->getColor(), currentTime);
            dispatch(i);
        }
    }
}

Vehicle* Parking::findBus(int color) {
    for (Vehicle* v : places) {                       // & para no copiar el bus
        if (v->getColor() == color && !v->isFull()) {
            return v;
        }
    }
    return nullptr;
}

bool Parking::isFull() {
    return places.size() >= PARKING_CAPACITY;
}
void Parking::receiveBus(const Vehicle& bus){
    //Clone crea una copia del bus recibido y lo agrega al parqueadero
    places.push_back(bus.clone());
}

const std::vector<Vehicle*>& Parking::getBuses() const {
    // Retorna los buses estacionados por referencia constante: se pueden leer pero no cambiar.
    // Ej: la ventana de Allegro los dibuja en los puestos de parqueo.
    return places;
}

void Parking::clear() {
    // Saca todos los buses del parqueadero.
    // Ej: places pasa de [bus 2, bus 7] a [].
    for (Vehicle* v : places){
        delete v; // Libera la memoria de cada bus
    }
    places.clear();
}