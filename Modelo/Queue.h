/**
 * @file Queue.h
 * @brief Declaración de la clase Queue.
 *
 * @details
 * Modela la fila estática de grupos de pasajeros en espera de ingresar a la
 * sala rotatoria (WaitingRoom) siguiendo una política FIFO (First-In, First-Out).
 * Permite extraer grupos completos o fraccionarlos según el cupo disponible.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   Queue
 *
 * Responsabilidades:
 *   - Encolar grupos de pasajeros al final de la fila estática (add()).
 *   - Extraer el primer grupo completo en orden FIFO (removerFirstPassanger()).
 *   - Extraer hasta un máximo de personas (takeFront()), dividiendo el primer grupo si excede el cupo.
 *   - Consultar si la fila está vacía (emptyFila()), vaciarla (clear()) y exponer sus elementos (getPassengers()).
 *
 * Colaboradores:
 *   - Passager:
 *       * Tipo de elemento almacenado y dividido dentro de la cola.
 *   - WaitingRoom:
 *       * Consume pasajeros desde Queue mediante takeFront() para llenar la fila rotatoria.
 *   - TextLevelLoader:
 *       * Pobla la cola inicial de pasajeros al cargar un nivel.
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
#include <string>
#ifndef QUEUE_H
#define QUEUE_H
class Queue {
private:
    std::vector<Passager> queue;//vector estatico donde estan los pasajeros esperando entrar a WaitingRoom y despacha en forma FIFO

public:
    void personQueue();//movimiento de los pasajeros
    Queue() = default;//constructor por defecto
    void add(const Passager& passager);
    void clear();
    // Saca el primer grupo completo de la fila y lo retorna (ya no es const porque modifica la fila).
    // Ej: si la fila es [azul 8, rojo 16], retorna azul 8 y la fila queda [rojo 16].
    Passager removerFirstPassanger (); // Permite sacar el primer pasajero
    bool emptyFila()const; //dice si la fila tiene personas (retorna True) o si no tiene personas (retorna False)

    // Saca del frente hasta maxAmount personas; si el primer grupo es más grande, lo divide.
    // Ej: fila [azul 16], takeFront(10) retorna azul 10 y en la fila queda azul 6.
    Passager takeFront(int maxAmount);

    // Permite consultar los grupos de la fila sin modificarlos (para dibujarlos).
    // Ej: la Vista recorre getPassengers() para dibujar a las personas en los caminos.
    const std::vector<Passager>& getPassengers() const;
};
#endif // QUEUE_H