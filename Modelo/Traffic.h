/**
 * @file Traffic.h
 * @brief Declaración de la clase Traffic.
 *
 * @details
 * Representa el tablero de tráfico bidimensional del juego Bus Fever Party.
 * Administra de forma polimórfica la colección de vehículos activos mediante
 * punteros Vehicle*, mantiene actualizada la cuadrícula de ocupación y evalúa
 * si un vehículo tiene vía libre para salir hacia el parqueadero.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   Traffic
 *
 * Responsabilidades:
 *   - Inicializar y redimensionar la cuadrícula del tablero liberando vehículos previos (initializeBoard()).
 *   - Ubicar vehículos en el tablero validando límites, dirección, ID único y colisiones (addBus()).
 *   - Retirar vehículos del tablero liberando sus celdas y su memoria dinámica (removeBus()).
 *   - Evaluar si un vehículo tiene despejado el camino hasta el borde según su dirección (canExit()).
 *   - Proveer consultas de búsqueda por ID, lista de vehículos y estado de la cuadrícula.
 *
 * Colaboradores:
 *   - Vehicle (y subclases Car, Van, Bus):
 *       * Almacena instancias clonadas (Vehicle*) y consulta su posición, longitud y dirección.
 *   - Controller y TextLevelLoader:
 *       * Poblan el tablero al cargar niveles y consultan movimientos válidos durante el juego.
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
#include <string>
#include "Bus.h"
 
/**
 * @brief Tablero de tráfico: guarda los buses del nivel y su posición en la cuadrícula.
 *
 * Decide si un bus puede salir (@ref canExit) y permite buscarlo por su id (@ref getBus).
 */
class Traffic {
private:
    /**
     * Matriz del tráfico, se accede como grid[y][x].
     * Cada celda guarda el ID del bus que la ocupa (los ids empiezan en 1).
     * 0 = celda libre.
     *
     * Ejes: y+1 = arriba, x+1 = derecha, y-1 = abajo, x-1 = izquierda.
     */
    std::vector<std::vector<int>> grid;
 
    // Los buses del nivel con todos sus datos (id, color, capacidad, dirección, posición).
    std::vector<Vehicle*> buses;
 
    // Traduce las direcciones a pasos dentro de la cuadrícula.
    static bool directionStep(const std::string& direction, int& dx, int& dy);
 
    // Retorna true si (x,y) está dentro del tablero.
    bool inBounds(int x, int y) const;
 
public:
    Traffic() = default;
    ~Traffic();
    Traffic(const Traffic&) = delete;
    Traffic& operator=(const Traffic&) = delete;
 
    // Crea un tablero vacío de width x height celdas.
    Traffic(int width, int height);
 
    // Inicializa el tablero y limpia los buses cargados previamente.
    void initializeBoard(int width, int height);

    // Agrega el bus al vector y marca sus celdas; retorna false si no puede ubicarse.
    bool addBus(const Vehicle& bus);
 
    // Quita el bus del nivel y libera sus celdas.
    bool removeBus(int id);
 
    /**
     *  Revisa si un bus tiene el camino libre hasta el borde del tablero.
     *  El bus que se quiere sacar.
     *  true si todas las celdas del camino valen 0, false si encuentra otro bus.
     */
    bool canExit(const Vehicle& bus) const;
 
    // Busca el bus por su identificación (id).
    Vehicle* getBus(int id);

    // Permite consultar los buses para mostrar sus datos en consola.
    const std::vector<Vehicle*>& getBuses() const;

    // Permite que la consola lea la cuadrícula.
    const std::vector<std::vector<int>>& getGrid() const;
 
    // Retorna la cantidad de buses que siguen en el tablero.
    int getBusCount() const;
};