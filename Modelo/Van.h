/**
 * @file Van.h
 * @brief Declaración de la clase Van, derivada de Vehicle.
 *
 * @details
 * Representa un vehículo tipo camioneta o van dentro del tablero de tráfico
 * del juego Bus Fever Party. Hereda de la clase base abstracta Vehicle con una
 * capacidad fija de 24 pasajeros y una longitud de 2 celdas en la cuadrícula.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   Van (hereda públicamente de Vehicle)
 *
 * Responsabilidades:
 *   - Inicializar una van con capacidad fija de 24 pasajeros, color, dirección y posición.
 *   - Retornar su longitud en el tablero (2 celdas) mediante getLength().
 *   - Proveer una copia polimórfica de sí misma mediante el método clone().
 *
 * Colaboradores:
 *   - Vehicle:
 *       * Clase base abstracta de la cual hereda atributos y comportamiento de embarque.
 *   - Traffic y Parking:
 *       * Almacenan y manipulan instancias de Van de forma polimórfica mediante Vehicle*.
 *   - TextLevelLoader:
 *       * Instancia objetos Van al leer registros de tipo "VAN" en el archivo de nivel.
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

class Van : public Vehicle {
public:
    // Un Vanro siempre tiene capacidad 16: no se pasa por parámetro.
    Van(int id, int color, const std::string& direction, int x, int y);

    int getLength() const override;

    Van* clone() const override;
};