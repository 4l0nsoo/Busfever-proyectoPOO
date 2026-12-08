/**
 * @file ParkingRenderer.h
 * @brief Declaración de la clase ParkingRenderer.
 *
 * @details
 * Renderiza en la ventana gráfica de Allegro 5 los vehículos estacionados en
 * los 4 puestos del parqueadero del Modelo (Parking). Sincroniza el estado
 * visual con el modelo y gestiona las animaciones de llegada desde el tablero
 * y desvanecimiento (fade-out) al ser despachados.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   ParkingRenderer (implementa IRenderable)
 *
 * Responsabilidades:
 *   - Sincronizar los vehículos representados visualmente con el estado de Parking (syncWithModel()).
 *   - Animar el desplazamiento y rotación de vehículos que llegan desde el tablero (startArrival()).
 *   - Renderizar cada vehículo escalado dentro de su puesto asignado y desvanecerlo al salir (draw()).
 *   - Consultar el puesto asignado a un vehículo según su color (slotOfColor()) y reiniciar la vista (reset()).
 *
 * Colaboradores:
 *   - IRenderable:
 *       * Interfaz gráfica que implementa mediante update() y draw().
 *   - Parking y Vehicle:
 *       * Consulta los vehículos actualmente estacionados sin modificar el modelo.
 *   - SpriteBank:
 *       * Provee los bitmaps correspondientes a cada color, longitud y cuadro de vehículo.
 *   - Animation:
 *       * Controla la alternancia cíclica de cuadros de animación de los vehículos estacionados.
 *   - SceneLayout:
 *       * Define las coordenadas y dimensiones de los 4 puestos de estacionamiento.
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
#include "../Modelo/Parking.h"
#include <vector>

class ParkingRenderer : public IRenderable {
private:
    // Parqueadero del modelo (solo lectura).
    // Ej: parking.getBuses() trae los buses que la consola mandó al estacionamiento.
    const Parking& parking;

    // Banco de sprites de los vehículos.
    // Ej: sprites.getVehicle(2, 1, 0) -> carro azul.
    const SpriteBank& sprites;

    // Animación de los buses estacionados (2 cuadros).
    // Ej: el motor vibra mientras esperan.
    Animation vehicleAnimation;

    // Un bus que se ve en el parqueadero. Si el modelo ya lo despachó, se queda
    // un momento más para que la gente alcance a subir.
    struct ShownBus {
        int id;
        int color;
        int length;
        int slot;
        bool traveling;
        float startX;
        float startY;
        float startAngle;
        float startScale;
        double elapsed;
        bool leaving;
        double leaveTime;
    };

    // Buses que se están dibujando (los del modelo y los que van saliendo).
    std::vector<ShownBus> shown;

    // Primer puesto que no tiene ningún bus dibujado.
    int freeSlot() const;

    // Compara con el modelo: agrega los buses nuevos y marca los que ya se fueron.
    void syncWithModel();

public:
    // Empieza la animación de un bus que acaba de salir del tablero.
    void startArrival(int id, int color, int length, float x, float y, float angle, float scale);

    // Borra todo lo dibujado (se llama al cargar un nivel).
    void reset();

    // Dice en qué puesto está el bus de ese color. Retorna false si no hay.
    bool slotOfColor(int color, int& slot) const;
    // Recibe el parqueadero y el banco de sprites.
    // Ej: ParkingRenderer parkingView(parking, sprites);
    ParkingRenderer(const Parking& parking, const SpriteBank& sprites);

    // Avanza la animación de los buses estacionados.
    // Ej: parkingView.update(1.0 / 60.0);
    void update(double seconds) override;

    // Dibuja los buses estacionados en sus puestos.
    // Ej: parkingView.draw(); después del tablero.
    void draw() const override;
};
