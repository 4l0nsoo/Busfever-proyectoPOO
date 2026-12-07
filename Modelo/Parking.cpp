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