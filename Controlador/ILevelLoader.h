/**
 * @file ILevelLoader.h
 * @brief Definición de la interfaz ILevelLoader.
 *
 * @details
 * Contrato que debe cumplir cualquier clase capaz de cargar un nivel del juego:
 * leer la fuente de datos y poblar el tablero (Traffic) con los vehículos y
 * la fila estática (Queue) con los grupos de pasajeros.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   ILevelLoader (interfaz con método virtual puro)
 *
 * Responsabilidades:
 *   - Definir el método virtual puro load() para poblar Traffic y Queue desde una ruta.
 *   - Proveer un destructor virtual por defecto para permitir destrucción polimórfica segura.
 *
 * Colaboradores:
 *   - TextLevelLoader:
 *       * Implementa la interfaz leyendo archivos de texto plano (.txt).
 *   - Controller:
 *       * Depende de esta abstracción y no de una implementación concreta (DIP).
 *   - Traffic y Queue:
 *       * Estructuras del Modelo que reciben los vehículos y pasajeros cargados.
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
#include <string>
#include "../Modelo/Traffic.h"
#include "../Modelo/Queue.h"

class ILevelLoader {
public:
    // Destructor virtual: permite destruir bien una clase hija desde un puntero a la interfaz.
    // Ej: delete loader; llama también al destructor de TextLevelLoader.
    virtual ~ILevelLoader() = default;

    // Llena traffic con los vehiculos y queue con los pasajeros del nivel; lanza excepción si falla.
    // Ej: loader.load("nivel1_facil.txt", traffic, queue);
    virtual void load(const std::string& path, Traffic& traffic, Queue& queue) const = 0;
};