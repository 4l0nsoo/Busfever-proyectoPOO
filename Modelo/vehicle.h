/**
 * @file Vehicle.h
 * @brief Declaración de la clase base abstracta Vehicle.
 *
 * @details
 * Define la jerarquía polimórfica de vehículos del juego Bus Fever Party.
 * Encapsula los atributos comunes (identificador, capacidad, color, dirección,
 * coordenadas y asientos disponibles) y declara los métodos virtuales puros
 * clone() y getLength() que deben implementar las clases derivadas.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   Vehicle (clase base abstracta)
 *
 * Responsabilidades:
 *   - Encapsular el estado común de todo vehículo: ID, capacidad, color, posición y dirección.
 *   - Gestionar el abordaje de pasajeros (board()) y verificar si está lleno (isFull()).
 *   - Definir el contrato polimórfico mediante clone() y getLength().
 *   - Proveer acceso controlado (getters y setters) a sus propiedades.
 *
 * Colaboradores:
 *   - Car, Van y Bus:
 *       * Clases concretas que heredan de Vehicle e implementan clone() y getLength().
 *   - Traffic, Parking y WaitingRoom:
 *       * Manipulan colecciones heterogéneas de vehículos a través de punteros y referencias Vehicle.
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

class Vehicle {
private:
    int id;
    int capacity;
    int color;
    std::string direction;
    int x;
    int y;
    int seatsLeft;

public:
    Vehicle(int id, int capacity, int color,const std::string& direction, int x, int y);

    virtual ~Vehicle() = default;

    virtual Vehicle* clone() const = 0;
    virtual int getLength() const = 0;

    int getCapacity() const;

    int board(int n);
    bool isFull() const;

    int getId() const;
    int getColor() const;
    const std::string& getDirection() const;
    int getX() const;
    int getY() const;
    int getSeatsLeft() const;

    void setx(int x);
    void sety(int y);
    void setDirection(const std::string& direction);
};