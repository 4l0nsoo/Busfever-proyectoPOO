/**
 * @file TextLevelLoader.h
 * @brief Definición de la clase TextLevelLoader
 *
 * @details
 * Carga niveles .txt con las secciones TABLERO, MATRIZ, PASAJEROS y VEHICULOS.
 * Interpreta CAR, VAN y BUS, crea sus objetos correspondientes y agrega
 * cada vehiculo a Traffic. Agrega los grupos de pasajeros a Queue.
 * Verifica los conteos declarados y lanza excepciones ante datos invalidos.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   TextLevelLoader
 *
 * Responsabilidades:
 *  - Abrir y leer línea a línea el archivo del nivel.
 *  - Ignorar comentarios (#) y líneas vacías.
 *  - Crear el tablero con las dimensiones de TABLERO.
 *  - Crear Car, Van y Bus desde VEHICULOS y agregarlos a Traffic.
 *  - Crear los grupos de PASAJEROS y agregarlos a Queue.
 *  - Validar que los conteos de vehiculos y pasajeros coincidan con los declarados.
 *
 * Colaboradores:
 *  - ILevelLoader:
 *      * Es la interfaz que implementa.
 *  - Traffic, Vehicle, Car, Van, Bus:
 *      * Recibe el tablero y los vehiculos del nivel.
 *  - Queue, Passager:
 *      * Recibe los grupos de pasajeros en el orden exacto del archivo.
 *
 * -----------------------------------------------------------------------------
 *
 * @author Santiago Caicedo Cabrera, Gabriela Castaño Castillo, Alonso Javier Diaz Veliz, Jesus Rodrigo Arango Arias, Luis Felipe Mosquera Machado
 * @email santiago.caicedo.cabrera@correounivalle.edu.co, gabriela.castano@correounivalle.edu.co, alonso.diaz@correounivalle.edu.co, arango.jesus@correounivalle.edu.co
 */

#pragma once
#include "ILevelLoader.h"

class TextLevelLoader : public ILevelLoader {
public:
    // Lee el archivo .txt y llena traffic y queue; lanza std::runtime_error si algo está mal.
    // Ej: loader.load("nivel2_normal.txt", traffic, queue); carga 71 vehiculos y 95 grupos.
    void load(const std::string& path, Traffic& traffic, Queue& queue) const override;
};
