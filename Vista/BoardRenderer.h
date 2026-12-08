/**
 * @file BoardRenderer.h
 * @brief Declaración de la clase BoardRenderer.
 *
 * @details
 * Renderiza el tablero bidimensional de tráfico dentro del panel inferior de
 * la escena en Allegro 5: dibuja las celdas redondeadas de la cuadrícula y
 * cada vehículo activo (Car, Van, Bus) escalado, animado y rotado según su
 * dirección de salida. También resuelve la selección de vehículos por clic
 * y su geometría visual para animaciones de salida.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   BoardRenderer (implementa IRenderable)
 *
 * Responsabilidades:
 *   - Calcular el tamaño de celda óptimo para ajustar la cuadrícula al panel (computeCellSize()).
 *   - Dibujar las celdas del tablero y los sprites animados/rotados de cada vehículo (draw()).
 *   - Actualizar el ciclo de animación de los vehículos en cada fotograma (update()).
 *   - Detectar el ID del vehículo ubicado bajo una coordenada de clic (vehicleAt()).
 *   - Calcular la posición, ángulo y escala visual de un vehículo específico (vehiclePose()).
 *
 * Colaboradores:
 *   - IRenderable:
 *       * Interfaz gráfica que implementa mediante los métodos update() y draw().
 *   - Traffic y Vehicle:
 *       * Consulta las dimensiones de la matriz y los atributos de cada vehículo activo.
 *   - SpriteBank:
 *       * Provee los bitmaps correspondientes al color, longitud y cuadro de cada vehículo.
 *   - Animation:
 *       * Controla la alternancia cíclica de cuadros de animación de los vehículos.
 *   - SceneLayout:
 *       * Define las coordenadas y dimensiones del panel destinado al tablero.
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
#include "IRenderable.h"
#include "Animation.h"
#include "SpriteBank.h"
#include "../Modelo/Traffic.h"

class BoardRenderer : public IRenderable {
private:
    // Tablero del modelo que se va a dibujar (solo lectura).
    // Ej: traffic.getBuses() trae los 34 buses del nivel fácil.
    const Traffic& traffic;

    // Banco de sprites de donde salen las imágenes de los vehículos.
    // Ej: sprites.getVehicle(1, 2, 0) -> bus mediano rojo.
    const SpriteBank& sprites;

    // Animación de los buses: 2 cuadros que se alternan.
    // Ej: el motor "vibra" y sale humo cada medio segundo.
    Animation vehicleAnimation;

    // Calcula el tamaño de una celda en píxeles para que el tablero quepa en el panel.
    // Ej: tablero de 8 x 8 -> celdas de 64 px; de 16 x 16 -> celdas de 30 px.
    float computeCellSize() const;

    // Retorna el ángulo de giro del sprite según la dirección del bus.
    // Ej: "derecha" -> 0; "abajo" -> 90 grados; "arriba" -> -90 grados (en radianes).
    static float directionAngle(const std::string& direction);

public:
    // Recibe el tablero y el banco de sprites.
    // Ej: BoardRenderer board(traffic, sprites);
    BoardRenderer(const Traffic& traffic, const SpriteBank& sprites);

    // Avanza la animación de los buses.
    // Ej: board.update(1.0 / 60.0);
    void update(double seconds) override;

    // Retorna el id del bus que está en la celda donde se hizo clic (0 si no hay bus).
    // Ej: vehicleAt(100, 200) -> 7 (bus con id 7); vehicleAt(300, 400) -> 0 (no hay bus).
    int vehicleAt(float mouseX, float mouseY) const;

    // Calcula dónde se ve dibujado el bus con ese id: centro (x, y), giro y escala del sprite.
    // Sirve para animar su salida hacia el parqueadero. Retorna false si no hay ese bus.
    bool vehiclePose(int id, float& x, float& y, float& angle, float& scale) const;

    // Dibuja las celdas y todos los buses del tablero.
    // Ej: board.draw(); después de dibujar el fondo.
    void draw() const override;
};
