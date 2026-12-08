/**
 * @file MuteButton.h
 * @brief Declaración de la clase MuteButton.
 *
 * @details
 * Representa el botón gráfico de silencio (mute) ubicado debajo del botón de
 * pausa en la interfaz de Allegro 5. Dibuja un altavoz con ondas de sonido o
 * con una cruz según el estado activo/silenciado, detecta la posición del
 * puntero para retroalimentación visual y determina si recibió un clic.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   MuteButton (implementa IRenderable)
 *
 * Responsabilidades:
 *   - Renderizar el botón con relieve e ícono de altavoz activo o silenciado (draw()).
 *   - Actualizar el estado visual de resaltado según la posición del cursor (setMousePosition()).
 *   - Verificar si una coordenada de clic cae dentro de los límites del botón (contains()).
 *   - Sincronizar su apariencia visual con el estado de silencio (setMuted()).
 *
 * Colaboradores:
 *   - IRenderable:
 *       * Interfaz gráfica que implementa mediante update() y draw().
 *   - SceneLayout:
 *       * Provee el ancho lógico de la escena para alinear el botón al margen derecho.
 *   - SceneryWindow:
 *       * Envía eventos de movimiento y clic del mouse y actualiza el estado de silencio.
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