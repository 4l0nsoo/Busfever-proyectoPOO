/**
 * @file WaitingRoom.h
 * @brief Declaración de la clase WaitingRoom.
 *
 * @details
 * Modela la sala de espera o fila rotatoria (glorieta) del juego Bus Fever Party
 * con capacidad máxima de 120 personas (CAPACITY = 120). Coordina la entrada de
 * pasajeros desde Queue, su embarque en vehículos compatibles estacionados en
 * Parking y la reposición automática tras cada abordaje.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   WaitingRoom
 *
 * Responsabilidades:
 *   - Transferir grupos desde Queue respetando el límite máximo de 120 personas (fillFromQueue()).
 *   - Embarcar pasajeros hacia vehículos compatibles estacionados en Parking (freePassager() / fillBus()).
 *   - Solicitar el despacho de vehículos llenos y actualizar el puntaje mediante ScoreManager.
 *   - Evaluar si quedan pasajeros esperando (bothRowsEmpty()) o si algún grupo puede abordar (someoneCanBoard()).
 *   - Vaciar la sala al cargar un nuevo nivel (clear()).
 *
 * Colaboradores:
 *   - Passager:
 *       * Representa los grupos activos en la fila rotatoria que se dividen o eliminan al abordar.
 *   - Parking y Vehicle:
 *       * Provee los vehículos estacionados por color para realizar el abordaje y despacho.
 *   - Queue:
 *       * Suministra nuevos grupos de pasajeros conforme se liberan cupos en la sala.
 *   - ScoreManager:
 *       * Recibe notificaciones de despacho cuando un vehículo completa su capacidad.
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
#include "Passager.h"
#include "Parking.h"
#include "Queue.h"
#include "ScoreManager.h"

class ScoreManager;
class WaitingRoom {
private:
    std::vector<Passager> seats;//el vector de la cantidad maxima de pasajeros a esperar por ser despachados
    Parking &parking;
    Queue &queue; 

public:
    // Cantidad máxima de personas que caben en la fila rotatoria (la glorieta).
    // Ej: con 120, si la fila estática tiene 856 personas, solo las primeras 120 entran.
    static const int CAPACITY = 120;

    WaitingRoom(Parking &p, Queue &q): parking(p), queue(q) {}; //como todos los metodos lo necesitan lo pasamos como construtor, si solo algunos los necesitaran lo pasaríamos como referencia a cada método
    void freePassager(Parking& slots, ScoreManager& scoreManager, double currentTime);//despacha pasajeros a el bus del mismo color del pasajero
    void fillBus(Vehicle& bus);

    // Vacía la fila rotatoria (se usa al cargar un nivel nuevo).
    // Ej: al pasar del nivel 1 al 2, la glorieta empieza vacía.
    void clear();

    // Pasa personas de la fila estática a la rotatoria hasta llenar CAPACITY.
    // Ej: si hay 100 personas y caben 120, pasan 20 más desde la fila estática.
    void fillFromQueue();

    // Retorna cuántas personas hay en total en la fila rotatoria.
    // Ej: dos grupos [rojo 16, azul 8] -> 24 personas.
    int getPeopleCount() const;

    // Permite consultar los grupos de la fila rotatoria sin modificarlos (para dibujarlos).
    // Ej: la Vista dibuja cada persona de cada grupo alrededor de la glorieta.
    const std::vector<Passager>& getSeats() const;
    
    bool bothRowsEmpty() const; // true si no queda nadie en la fila rotatoria ni en la estátic

    // Retorna true si algún grupo de la rotatoria tiene un bus de su color con asientos libres.
    bool someoneCanBoard() const;
};
