#pragma once
#include <vector>
#include "Bus.h"
#include "vehicle.h"

class Parking {
private:
    std::vector<Vehicle*> places;

public:
    static const int PARKING_CAPACITY = 4; // Cantidad de areas de parkeos definidos como constantes
    Parking() = default;
    ~Parking();
    Parking(const Parking&) = delete; // Evita la copia de objetos Parking
    Parking& operator=(const Parking&) = delete; // Evita la asignación de objetos
    
    void receiveBus( const Vehicle& bus);//recibe lso buses que salen de traffic
    Vehicle* findBus(int color);
    void dispatch(int b);//despacha los buses llenos
    void dispatchFullBuses(); // NUEVO: despacha todos los buses que ya se llenaron
    bool isFull();

    // Permite consultar los buses estacionados sin modificarlos (para mostrarlos en la ventana).
    // Ej: la Vista dibuja el bus places[0] en el puesto 1 y places[1] en el puesto 2.
    const std::vector<Vehicle*>& getBuses() const;

    // Vacía el parqueadero (se usa al cargar un nivel nuevo).
    // Ej: si en el nivel 1 se estacionaron 3 buses, el nivel 2 empieza con el parqueadero vacío.
    void clear();
};
