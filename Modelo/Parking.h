/**
 * @file Parking.h
 * @brief Declaración de la clase Parking.
 *
 * @details
 * Representa la zona de estacionamiento del juego Bus Fever Party con capacidad
 * máxima de 4 vehículos (PARKING_CAPACITY = 4). Administra de forma polimórfica
 * los vehículos estacionados mediante punteros Vehicle*, gestiona su búsqueda
 * por color y coordina su despacho y puntuación a través de ScoreManager.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   Parking
 *
 * Responsabilidades:
 *   - Recibir vehículos que salen de Traffic mediante clonación polimórfica (receiveBus()).
 *   - Controlar el límite máximo de 4 puestos de estacionamiento (isFull()).
 *   - Buscar vehículos estacionados con asientos disponibles según su color (findBus()).
 *   - Despachar vehículos llenos, liberar su memoria y registrar el puntaje (dispatch() / dispatchFullBuses()).
 *   - Vaciar el parqueadero y liberar memoria al reiniciar nivel o destruir la instancia (clear()).
 *
 * Colaboradores:
 *   - Vehicle (y subclases Car, Van, Bus):
 *       * Almacena copias polimórficas (Vehicle*) de los vehículos estacionados.
 *   - ScoreManager:
 *       * Calcula y acumula puntos cada vez que se despacha un vehículo lleno.
 *   - Controller y WaitingRoom:
 *       * Coordinan la llegada de vehículos y el embarque de pasajeros compatibles.
 *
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
#pragma once
#include <vector>
#include "Bus.h"
#include "vehicle.h"
#include "ScoreManager.h"

class Parking {
private:
    std::vector<Vehicle*> places;

public:
    static const int PARKING_CAPACITY = 4; // Cantidad de areas de parkeos definidos como constantes
    Parking() = default;
    ~Parking();
    Parking(const Parking&) = delete; // Evita la copia de objetos Parking
    Parking& operator=(const Parking&) = delete; // Evita la asignación de objetos
    ScoreManager scoreManager; // NUEVO: gestor de puntuación
    ScoreManager& getScoreManager() {
        return scoreManager;
    }
    const ScoreManager& getScoreManager() const {
        return scoreManager;
    }

    void receiveBus( const Vehicle& bus);//recibe lso buses que salen de traffic
    Vehicle* findBus(int color);
    void dispatch(int b);//despacha los buses llenos
    void dispatchFullBuses(ScoreManager& scoreManager, double currentTime); // NUEVO: despacha todos los buses que ya se llenaron
    bool isFull();

    // Permite consultar los buses estacionados sin modificarlos (para mostrarlos en la ventana).
    // Ej: la Vista dibuja el bus places[0] en el puesto 1 y places[1] en el puesto 2.
    const std::vector<Vehicle*>& getBuses() const;

    // Vacía el parqueadero (se usa al cargar un nivel nuevo).
    // Ej: si en el nivel 1 se estacionaron 3 buses, el nivel 2 empieza con el parqueadero vacío.
    void clear();
};
