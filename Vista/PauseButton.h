/**
 * @file PauseButton.h
 * @brief Declaración de la clase PauseButton.
 *
 * @details
 * Representa el botón gráfico de pausa ubicado en la esquina superior derecha
 * de la ventana de juego en Allegro 5. Renderiza un botón con relieve e ícono
 * de dos barras verticales, detecta si el cursor está encima para resaltarse
 * y determina si recibió un clic del jugador.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   PauseButton (implementa IRenderable)
 *
 * Responsabilidades:
 *   - Dibujar el botón de pausa con relieve y símbolo de dos barras (draw()).
 *   - Actualizar su estado visual de resaltado según la posición del cursor (setMousePosition()).
 *   - Verificar si una coordenada de clic cae dentro de los límites del botón (contains()).
 *
 * Colaboradores:
 *   - IRenderable:
 *       * Interfaz gráfica que implementa mediante update() y draw().
 *   - SceneLayout:
 *       * Provee el ancho lógico de la ventana para posicionar el botón en el margen superior derecho.
 *   - SceneryWindow:
 *       * Envía las coordenadas del mouse y consulta si se hizo clic para activar el menú de pausa.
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

class PauseButton : public IRenderable {
private:
    // Centro del botón en x y en y.
    // Ej: (530, 46) -> esquina de arriba a la derecha.
    float centerX;
    float centerY;

    // Indica si el mouse está encima del botón.
    // Ej: true -> el botón se ve más claro.
    bool hovered;

public:
    // Crea el botón en la esquina de arriba a la derecha.
    // Ej: PauseButton pauseButton;
    PauseButton();

    // Recibe la posición del mouse (en medidas del diseño) para iluminarse.
    // Ej: pauseButton.setMousePosition(530, 46); -> se ilumina.
    void setMousePosition(float x, float y);

    // Retorna true si el punto (x, y) está sobre el botón.
    // Ej: contains(530, 46) -> true; contains(100, 500) -> false.
    bool contains(float x, float y) const;

    // El botón no tiene animación, así que no hace nada.
    // Ej: pauseButton.update(0.016); no cambia nada.
    void update(double seconds) override;

    // Dibuja el botón azul con las dos barras blancas.
    // Ej: pauseButton.draw(); después de los buses.
    void draw() const override;
};
