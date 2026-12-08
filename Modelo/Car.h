/**
 * @file Car.h
 * @brief Declaración de la clase Car, derivada de Vehicle.
 *
 * @details
 * Representa un vehículo tipo automóvil compacto dentro del tablero de tráfico
 * del juego Bus Fever Party. Hereda de Vehicle con una capacidad fija de 16
 * pasajeros y una longitud de 1 celda en la cuadrícula.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   Car (hereda públicamente de Vehicle)
 *
 * Responsabilidades:
 *   - Inicializar un automóvil con capacidad fija de 16 pasajeros, color, dirección y posición.
 *   - Retornar su longitud en el tablero (1 celda) mediante getLength().
 *   - Proveer una copia polimórfica de sí mismo mediante el método clone().
 *
 * Colaboradores:
 *   - Vehicle:
 *       * Clase base abstracta de la cual hereda atributos y operaciones de embarque.
 *   - Traffic y Parking:
 *       * Almacenan y gestionan instancias de Car a través de punteros Vehicle*.
 *   - TextLevelLoader:
 *       * Instancia objetos Car al leer registros de tipo "CAR" en el archivo de nivel.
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
#include "Vehicle.h"

class Car : public Vehicle {
public:
    // Un carro siempre tiene capacidad 16: no se pasa por parámetro.
    Car(int id, int color, const std::string& direction, int x, int y);

    int getLength() const override;

    Car* clone() const override;
};