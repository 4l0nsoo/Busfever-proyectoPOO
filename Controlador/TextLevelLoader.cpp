/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación del método load() de la clase TextLevelLoader. Procesa
    archivos de nivel (.txt), omite comentarios y líneas vacías, valida las
    secciones TABLERO, MATRIZ, PASAJEROS y VEHICULOS, construye los objetos
    polimórficos Car, Van y Bus, y verifica la integridad de los conteos.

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
#include "TextLevelLoader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Modelo/Vehicle.h"
#include "Modelo/Car.h"
#include "Modelo/Van.h"
#include "Modelo/Bus.h"

void TextLevelLoader::load(const std::string& path, Traffic& traffic, Queue& queue) const {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("No se pudo abrir el archivo del nivel: " + path);
    }

    // La matriz del archivo es una referencia visual. El tablero real
    // se construye con las posiciones y tipos de la seccion VEHICULOS.
    enum class Section { NONE, MATRIX, PASSENGERS, VEHICLES };
    Section section = Section::NONE;

    int expectedPassengers = -1;
    int loadedPassengers = 0;
    int expectedVehicles = -1;
    int loadedVehicles = 0;
    bool boardInitialized = false;
    std::string line;
    int lineNumber = 0;

    // Lee todo el archivo. Ignora lineas vacias y comentarios (#).
    while (std::getline(file, line)) {
        ++lineNumber;
        const std::size_t firstCharacter = line.find_first_not_of(" \t\r");
        if (firstCharacter == std::string::npos || line[firstCharacter] == '#') {
            continue;
        }

        std::istringstream iss(line);
        std::string first;
        iss >> first;

        if (first == "TABLERO") {
            int width = 0, height = 0;
            if (!(iss >> width >> height) || width <= 0 || height <= 0) {
                throw std::runtime_error("Dimensiones invalidas en linea " + std::to_string(lineNumber));
            }
            traffic.initializeBoard(width, height);
            queue.clear();
            boardInitialized = true;
            section = Section::NONE;
            continue;
        }

        if (first == "MATRIZ") {
            section = Section::MATRIX;
            continue;
        }
        if (first == "PASAJEROS") {
            if (!(iss >> expectedPassengers) || expectedPassengers < 0) {
                throw std::runtime_error("Cantidad de pasajeros invalida en linea " + std::to_string(lineNumber));
            }
            section = Section::PASSENGERS;
            continue;
        }
        if (first == "VEHICULOS") {
            if (!(iss >> expectedVehicles) || expectedVehicles < 0) {
                throw std::runtime_error("Cantidad de vehiculos invalida en linea " + std::to_string(lineNumber));
            }
            section = Section::VEHICLES;
            continue;
        }

        // Reinicia la lectura para procesar tambien el primer campo.
        iss.clear();
        iss.str(line);

        switch (section) {
            case Section::MATRIX:
                // La matriz permite visualizar el nivel, no se usa para construirlo.
                break;

            case Section::PASSENGERS: {
                int color = 0, quantity = 0;
                if (!(iss >> color >> quantity) || color <= 0 || quantity <= 0) {
                    throw std::runtime_error("Pasajeros invalidos en linea " + std::to_string(lineNumber));
                }
                queue.add(Passager(color, quantity));
                ++loadedPassengers;
                break;
            }

            case Section::VEHICLES: {
                if (!boardInitialized) {
                    throw std::runtime_error("Defina TABLERO antes de VEHICULOS");
                }
                std::string type, direction;
                int id = 0, color = 0, x = 0, y = 0;
                if (!(iss >> type >> id >> color >> x >> y >> direction)) {
                    throw std::runtime_error("Datos de vehiculo invalidos en linea " + std::to_string(lineNumber));
                }

                bool added = false;
                if (type == "CAR") {
                    Car car(id, color, direction, x, y);
                    added = traffic.addBus(car);
                } else if (type == "VAN") {
                    Van van(id, color, direction, x, y);
                    added = traffic.addBus(van);
                } else if (type == "BUS") {
                    Bus bus(id, color, direction, x, y);
                    added = traffic.addBus(bus);
                } else {
                    throw std::runtime_error("Tipo de vehiculo desconocido '" + type + "' en linea " + std::to_string(lineNumber));
                }

                if (!added) {
                    throw std::runtime_error("No se pudo agregar el vehiculo " + std::to_string(id) +
                                             " (linea " + std::to_string(lineNumber) + ")");
                }
                ++loadedVehicles;
                break;
            }

            case Section::NONE:
                throw std::runtime_error("Linea fuera de una seccion en linea " + std::to_string(lineNumber));
        }
    }

    if (!boardInitialized) {
        throw std::runtime_error("Falta la seccion TABLERO");
    }
    if (expectedPassengers < 0 || loadedPassengers != expectedPassengers) {
        throw std::runtime_error("La cantidad de grupos de pasajeros no coincide con el nivel");
    }
    if (expectedVehicles < 0 || loadedVehicles != expectedVehicles) {
        throw std::runtime_error("La cantidad de vehiculos no coincide con el nivel");
    }
}
