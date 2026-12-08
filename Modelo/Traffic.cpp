/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase Traffic. Contiene la lógica para
    inicializar la matriz del tablero, validar direcciones y límites, ubicar y
    remover vehículos gestionando su memoria dinámica, y verificar rutas libres
    de salida mediante canExit().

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
#include "Traffic.h"
#include <stdexcept>

// Constructor
Traffic::Traffic(int width, int height)
    : grid() {
    initializeBoard(width, height);
}

void Traffic::initializeBoard(int width, int height) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Las dimensiones del tablero deben ser positivas");
    }

    grid.assign(height, std::vector<int>(width, 0));
    for (Vehicle* v : buses) delete v;
    buses.clear();
}

// Traduce una dirección a pasos dentro de la cuadrícula.
bool Traffic::directionStep(const std::string& direction, int& dx, int& dy) {
    if (direction == "arriba")         { dx = 0;  dy = 1;  return true; }
    if (direction == "abajo")          { dx = 0;  dy = -1; return true; }
    if (direction == "derecha")        { dx = 1;  dy = 0;  return true; }
    if (direction == "izquierda")      { dx = -1; dy = 0;  return true; }
    return false;
}

// Retorna false cuando la posición está fuera de los límites del tablero.
bool Traffic::inBounds(int x, int y) const {
    return y >= 0 && y < static_cast<int>(grid.size()) &&
           x >= 0 && x < static_cast<int>(grid[y].size());
}
 

Traffic::~Traffic() {
    for (Vehicle* v : buses) delete v;
}

bool Traffic::addBus(const Vehicle& bus) {
    int dx, dy;
    if (bus.getId() <= 0 || !directionStep(bus.getDirection(), dx, dy)) return false;

    for (const Vehicle* current : buses) {
        if (current->getId() == bus.getId()) return false;
    }
 
    // Las coordenadas del nivel son la esquina inferior izquierda; las celdas crecen en x o y.
    int length = bus.getLength();
    if (length <= 0) return false;

    const int cellDx = dx == 0 ? 0 : 1;
    const int cellDy = dy == 0 ? 0 : 1;
    for (int i = 0; i < length; i++) {
        int cx = bus.getX() + cellDx * i;
        int cy = bus.getY() + cellDy * i;
        if (!inBounds(cx, cy) || grid[cy][cx] != 0) return false;
    }
    for (int i = 0; i < length; i++) {
        int cx = bus.getX() + cellDx * i;
        int cy = bus.getY() + cellDy * i;
        grid[cy][cx] = bus.getId();
    }
    buses.push_back(bus.clone());
    return true;
}
 
bool Traffic::removeBus(int id) {
    for (size_t i = 0; i < buses.size(); i++) {
        if (buses[i]->getId() == id) {
            // Liberar las celdas del grid que tenían este id.
            for (auto& row : grid)
                for (int& cell : row)
                    if (cell == id) cell = 0;
            delete buses[i];        
            buses.erase(buses.begin() + i);
            return true;
        }
    }
    return false;
}
 
bool Traffic::canExit(const Vehicle& bus) const {
    int dx, dy;

    if (!directionStep(bus.getDirection(), dx, dy))
        return false;

    if (!inBounds(bus.getX(), bus.getY()))
        return false;

    const int length = bus.getLength();
    if (length <= 0)
        return false;

    int x = bus.getX();
    int y = bus.getY();

    // Comenzar justo después del extremo delantero.
    if (dx > 0) x += length;
    if (dx < 0) x -= 1;
    if (dy > 0) y += length;
    if (dy < 0) y -= 1;

    while (inBounds(x, y)) {
        if (grid[y][x] != 0)
            return false;

        x += dx;
        y += dy;
    }

    return true;
}

Vehicle* Traffic::getBus(int id) {
    for (const Vehicle* b : buses) {
        if (b->getId() == id) return const_cast<Vehicle*>(b);
    }
    return nullptr;
}

const std::vector<Vehicle*>& Traffic::getBuses() const {
    return buses;
}
 
const std::vector<std::vector<int>>& Traffic::getGrid() const {
    return grid;
}
 
int Traffic::getBusCount() const {
    return static_cast<int>(buses.size());
}