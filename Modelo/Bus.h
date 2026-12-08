/**
 * @file Bus.h
 * @brief Declaración de la clase Bus, derivada de Vehicle.
 *
 * @details
 * Representa un vehículo tipo bus dentro del tablero de tráfico del juego
 * Bus Fever Party. Hereda de la clase base abstracta Vehicle y define una
 * capacidad fija de 40 pasajeros y una longitud de 3 celdas en la cuadrícula.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   Bus (hereda públicamente de Vehicle)
 *
 * Responsabilidades:
 *   - Inicializar un bus con capacidad fija de 40 pasajeros, color, dirección y posición.
 *   - Retornar su longitud en el tablero (3 celdas) mediante getLength().
 *   - Proveer una copia polimórfica de sí mismo mediante el método clone().
 *
 * Colaboradores:
 *   - Vehicle:
 *       * Clase base abstracta de la cual hereda atributos y comportamiento común.
 *   - Traffic y Parking:
 *       * Almacenan y manipulan instancias de Bus de forma polimórfica mediante Vehicle*.
 *   - TextLevelLoader:
 *       * Instancia objetos Bus al interpretar registros de tipo "BUS" en el archivo de nivel.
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

class Bus : public Vehicle {
public:
    Bus(int id, int color, const std::string& direction, int x, int y);

    Bus* clone() const override;
    int getLength() const override;
};