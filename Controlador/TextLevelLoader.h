/**
 * @file TextLevelLoader.h
 * @brief Definición de la clase TextLevelLoader.
 *
 * @details
 * Implementa la interfaz ILevelLoader para leer archivos de nivel en formato
 * texto plano (.txt) estructurados en las secciones TABLERO, MATRIZ, PASAJEROS
 * y VEHICULOS, instanciando vehículos polimórficos (Car, Van, Bus) y grupos
 * de pasajeros en el Modelo.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   TextLevelLoader (implementa ILevelLoader)
 *
 * Responsabilidades:
 *   - Abrir y analizar línea a línea el archivo de configuración del nivel.
 *   - Inicializar el tablero de Traffic con las dimensiones especificadas.
 *   - Instanciar objetos Car, Van y Bus desde la sección VEHICULOS y ubicarlos.
 *   - Crear los grupos Passager desde la sección PASAJEROS y encolarlos en Queue.
 *   - Validar el formato y los conteos declarados lanzando excepciones en caso de error.
 *
 * Colaboradores:
 *   - ILevelLoader:
 *       * Interfaz base que implementa mediante el método load().
 *   - Traffic, Vehicle, Car, Van, Bus:
 *       * Reciben la configuración del tablero y las instancias de vehículos.
 *   - Queue y Passager:
 *       * Almacenan los grupos de pasajeros en el orden definido por el archivo.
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
#include "ILevelLoader.h"

class TextLevelLoader : public ILevelLoader {
public:
    // Lee el archivo .txt y llena traffic y queue; lanza std::runtime_error si algo está mal.
    // Ej: loader.load("nivel2_normal.txt", traffic, queue); carga 71 vehiculos y 95 grupos.
    void load(const std::string& path, Traffic& traffic, Queue& queue) const override;
};
