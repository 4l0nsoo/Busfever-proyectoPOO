/**
 * @file MuteButton.h
 * @brief Definición de la clase MuteButton
 *
 * @details
 * Botón para silenciar el sonido (la música de fondo y los efectos), justo debajo del botón de pausa (con
 * el mismo tamaño y estilo). Dibuja un parlante blanco: con ondas de sonido si el
 * sonido está activo, o con una X sobre un botón gris si está silenciado. Solo dibuja y
 * dice si se le hizo clic: quienes silencian son LoopingSound y SoundEffect.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   MuteButton (implementa IRenderable)
 *
 * Responsabilidades:
 *  - Dibujar el botón con el parlante (con ondas o con una X).
 *  - Iluminarse cuando el mouse está encima.
 *  - Decir si un punto está sobre el botón.
 *
 * Colaboradores:
 *  - IRenderable:
 *      * Es la interfaz que implementa para dibujarse como una capa más.
 *  - SceneryWindow:
 *      * Le pasa el mouse, le pregunta si se hizo clic y le avisa si la música está silenciada.
 *
 * -----------------------------------------------------------------------------
 *
 * @author Santiago Caicedo Cabrera, Gabriela Castaño Castillo, Alonso Javier Diaz Veliz, Jesus Rodrigo Arango Arias, Luis Felipe Mosquera Machado
 * @email santiago.caicedo.cabrera@correounivalle.edu.co, gabriela.castano@correounivalle.edu.co, alonso.diaz@correounivalle.edu.co, arango.jesus@correounivalle.edu.co
 */

#pragma once
#include "IRenderable.h"

class MuteButton : public IRenderable {
private:
    // Centro del botón en x y en y.
    // Ej: (530, 116) -> debajo del botón de pausa.
    float centerX;
    float centerY;

    // Indica si el mouse está encima del botón.
    // Ej: true -> el botón se ve más claro.
    bool hovered;

    // Indica si la música está silenciada (cambia el dibujo del botón).
    // Ej: true -> botón gris con una X.
    bool muted;

public:
    // Crea el botón debajo del botón de pausa, con la música sonando.
    // Ej: MuteButton muteButton;
    MuteButton();

    // Recibe la posición del mouse (en medidas del diseño) para iluminarse.
    // Ej: muteButton.setMousePosition(530, 116); -> se ilumina.
    void setMousePosition(float x, float y);

    // Retorna true si el punto (x, y) está sobre el botón.
    // Ej: contains(530, 116) -> true; contains(100, 500) -> false.
    bool contains(float x, float y) const;

    // Cambia el dibujo según si la música está silenciada.
    // Ej: muteButton.setMuted(true) -> parlante con X.
    void setMuted(bool muted);

    // El botón no tiene animación, así que no hace nada.
    // Ej: muteButton.update(0.016); no cambia nada.
    void update(double seconds) override;

    // Dibuja el botón con el parlante.
    // Ej: muteButton.draw(); después del botón de pausa.
    void draw() const override;
};