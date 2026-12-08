/**
 * @file IRenderable.h
 * @brief Definición de la interfaz IRenderable.
 *
 * @details
 * Define el contrato polimórfico para todos los elementos visuales que se
 * actualizan y dibujan en la ventana gráfica de Allegro 5 (escenario, tablero,
 * vehículos, pasajeros y parqueadero). Permite que SceneryWindow gestione una
 * colección heterogénea de componentes gráficos sin acoplarse a sus tipos concretos.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   IRenderable (interfaz con métodos virtuales puros)
 *
 * Responsabilidades:
 *   - Definir el método virtual puro update(seconds) para avanzar estados de animación.
 *   - Definir el método virtual puro draw() para renderizar el elemento en pantalla.
 *   - Proveer un destructor virtual por defecto para destrucción polimórfica segura.
 *
 * Colaboradores:
 *   - Scenery, BoardRenderer, PassengerRenderer, ParkingRenderer:
 *       * Clases concretas de la Vista que implementan update() y draw().
 *   - SceneryWindow:
 *       * Invoca polimórficamente update() y draw() sobre cada objeto IRenderable.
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

class IRenderable {
public:
    // Destructor virtual: destruye bien una clase hija desde un puntero a la interfaz.
    // Ej: si se borra un IRenderable* que es un BoardRenderer, se llama al destructor correcto.
    virtual ~IRenderable() = default;

    // Avanza las animaciones según los segundos que pasaron desde el cuadro anterior.
    // Ej: update(1.0 / 60.0) avanza 0.016 segundos.
    virtual void update(double seconds) = 0;

    // Dibuja el elemento en la ventana.
    // Ej: el fondo se dibuja primero y los buses al final, encima de todo.
    virtual void draw() const = 0;
};
