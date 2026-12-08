/**
 * @file Passager.h
 * @brief Declaración de la clase Passager.
 *
 * @details
 * Representa un grupo de pasajeros de un mismo color dentro del juego
 * Bus Fever Party. Almacena el identificador numérico de su color y la cantidad
 * de personas que conforman el grupo, permitiendo dividirlo dinámicamente
 * cuando solo una fracción aborda un vehículo o pasa a la sala de espera.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   Passager
 *
 * Responsabilidades:
 *   - Almacenar el color identificador del grupo y la cantidad de integrantes.
 *   - Dividir el grupo en dos partes mediante split(n) según los cupos disponibles.
 *   - Proveer acceso de lectura a sus atributos (getColor(), getGroupAmount()).
 *
 * Colaboradores:
 *   - Queue:
 *       * Almacena la secuencia inicial de grupos de pasajeros del nivel.
 *   - WaitingRoom:
 *       * Gestiona los grupos activos en la fila rotatoria y su embarque en vehículos.
 *   - TextLevelLoader:
 *       * Instancia objetos Passager al leer la sección PASAJEROS del archivo de nivel.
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

class Passager {
private:
    int color; // Color del pasajero
    int groupAmount;// Cantidad de personas en un grupo

public:
    Passager(int color, int groupAmount);

    // Parte el grupo: resta n a groupAmount y devuelve un grupo nuevo de n
    Passager split(int n);

    // Getters para color y groupAmount porque son atributos privados
    int getColor() const { return color; }
    int getGroupAmount() const { return groupAmount; }
};