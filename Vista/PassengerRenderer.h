/**
 * @file PassengerRenderer.h
 * @brief Declaración de la clase PassengerRenderer.
 *
 * @details
 * Renderiza y anima a todos los pasajeros del nivel en Allegro 5 mediante un
 * sistema de peatones (walkers) con simulación cinemática y resolución de
 * colisiones. Gestiona el desplazamiento en los carriles de acceso, la rotación
 * orbital alrededor de la glorieta (WaitingRoom) y el embarque animado hacia
 * los vehículos estacionados (ParkingRenderer).
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   PassengerRenderer (implementa IRenderable)
 *
 * Responsabilidades:
 *   - Calcular la geometría de los carriles curvos (Bézier) y los anillos de la glorieta.
 *   - Sincronizar los caminantes visuales con los grupos de Queue y WaitingRoom (syncWithModel()).
 *   - Actualizar desplazamientos, turnos de entrada y animaciones de abordaje (update()).
 *   - Detectar y resolver colisiones entre peatones evitando solapamientos (resolveCollisions()).
 *   - Renderizar todos los pasajeros ordenados por profundidad vertical (draw()).
 *
 * Colaboradores:
 *   - IRenderable:
 *       * Interfaz gráfica que implementa mediante update() y draw().
 *   - Queue, WaitingRoom y Passager:
 *       * Consulta los grupos de pasajeros en espera y en la sala rotatoria.
 *   - ParkingRenderer:
 *       * Consulta el puesto de estacionamiento destino cuando un grupo aborda un vehículo.
 *   - SpriteBank y Animation:
 *       * Proveen los sprites de personajes y los cuadros de animación de caminata y espera.
 *   - SceneLayout:
 *       * Define las coordenadas de la glorieta, los caminos de acceso y los puestos de parqueo.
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
#include "../Modelo/Queue.h"
#include "../Modelo/WaitingRoom.h"
#include "ParkingRenderer.h"
#include <vector>

class PassengerRenderer : public IRenderable {
private:
    // Una fila de puestos en el camino: su centro y hacia dónde se acomodan a lo ancho.
    // Ej: centro (78, 100) y normal (1, 0) -> las 3 personas quedan en x = 61.5, 78 y 94.5.
    struct LaneRow {
        float x;
        float y;
        float normalX;
        float normalY;
        float dist;
    };
// un punto del camino con su distancia acumulada desde la entrada
    struct PathPoint { float x; float y; float dist; float normalX; float normalY; };
    // Un puesto de la glorieta: en qué anillo está y su ángulo de partida.
    // Ej: {2, 0.13} -> anillo de afuera, un poco detrás del embarque.
    struct RingSlot {
        int ring;
        float baseAngle;
    };

    // Un caminante: una persona con posición propia que se mueve y choca con las demás.
    // Ej: persona roja en (150, 230) que va hacia el puesto 5 de la glorieta.
    struct Walker {
        float x;
        float y;
        int color;
        int frameOffset;
        bool inRing;
        int slot;
        int lane;
        bool moving;
        // Desfase en ángulo con su puesto cuando se está acomodando en la glorieta (0 = ya llegó).
        float lag;
        float lagStart;
        float startRx;
        float startRy;
        float pos = 0.0f;
        float lateral = 0.0f;
        bool entering = false;
        int ringSlot = 0;
    };

    // Fila estática del modelo (personas esperando en los caminos).
    // Ej: en el nivel fácil quedan 736 personas fuera de la glorieta.
    const Queue& queue;

    // Fila rotatoria del modelo (personas en la glorieta).
    // Ej: hasta 120 personas.
    const WaitingRoom& waitingRoom;

    // Banco de sprites de donde salen las imágenes de las personas.
    // Ej: sprites.getPerson(4, 1) -> persona verde en el cuadro 1.
    const SpriteBank& sprites;

    // Animación de caminar (rápida) para quien se está moviendo.
    // Ej: cambia de cuadro cada 0.14 segundos.
    Animation walkAnimation;

    // Animación de esperar (lenta) para quien está quieto en la fila.
    // Ej: cambia de cuadro cada 0.45 segundos, como alguien impaciente.
    Animation idleAnimation;

    // Ángulo que ha girado la glorieta (en radianes); baja para girar en contra del reloj.
    // Ej: después de un rato vale -3.14 (media vuelta).
    float ringAngle;

    // Puestos de espera del camino izquierdo (el derecho es su espejo), todos fuera de la glorieta.
    // Ej: la fila 0 es la que queda pegada al borde de la glorieta.
    std::vector<LaneRow> laneRows;
    std::vector<float> rowTable;
    int firstRow;
    std::vector<PathPoint> lanePath;

    // Puestos de la glorieta ordenados desde el embarque hacia atrás.
    // Ej: el puesto 0 está frente al paso peatonal.
    std::vector<RingSlot> ringSlots;

    // Todos los caminantes del nivel actual.
    // Ej: 120 en la glorieta + los que quepan en los caminos.
    std::vector<Walker> walkers;

    // Una persona que sube a un bus: sale de donde estaba y camina a su puesto.
    struct Boarder {
        float startX;
        float startY;
        float targetX;
        float targetY;
        int color;
        int frameOffset;
        float elapsed;
        float duration;
    };

    // Personas que están caminando hacia un bus en este momento.
    std::vector<Boarder> boarders;

    // Un grupo de la fila estática tal como estaba la última vez.
    struct Group {
        int color;
        int amount;
    };

    // Fila estática de la última vez (para saber quién pasó a la glorieta).
    std::vector<Group> lastQueue;

    // Grupos que ya salieron de la fila; mantiene a cada grupo en su mismo camino.
    int laneOffset;
    float gateTimer[2];

    // Calcula los puestos de espera siguiendo la forma del camino, sin entrar a la glorieta.
    // Ej: se llama una sola vez en el constructor.
    void buildLaneRows();
    void lanePoint(float pos, float lateral, int lane, float& x, float& y) const;
    float rowDist(int k) const;
    bool rowsTooClose(float distA, float distB) const;
    void joinRing(Walker& walker) const;

    // Calcula los puestos de la glorieta, más puestos en los anillos más grandes.
    // Ej: 31 adentro, 40 en el medio y 49 afuera = 120.
    void buildRingSlots();

    // Retorna dónde debe estar ahora un caminante (su puesto, que en la glorieta gira).
    // Ej: un caminante del camino derecho, puesto 4 -> (481.5, 150).
    void targetOf(const Walker& walker, float& x, float& y) const;

    // Separa a los caminantes que se están chocando.
    // Ej: si dos están a 8 px y deben estar a 13 px, cada uno se corre 2.5 px.
    void resolveCollisions();

public:
    // Recibe la fila estática, la fila rotatoria y el banco de sprites.
    // Ej: PassengerRenderer passengers(queue, waitingRoom, sprites);
    PassengerRenderer(const Queue& queue, const WaitingRoom& waitingRoom, const SpriteBank& sprites);

    // Vuelve a crear los caminantes leyendo el modelo (se llama al cargar un nivel).
    // Ej: después de controller.loadLevel(...), passengers.syncWithModel();
    void syncWithModel(const ParkingRenderer* parkingView = nullptr);

    // Mueve a los caminantes, resuelve choques y avanza las animaciones.
    // Ej: passengers.update(1.0 / 60.0);
    void update(double seconds) override;

    // Dibuja a todos los caminantes ordenados de arriba a abajo.
    // Ej: passengers.draw(); después del fondo y antes de los buses.
    void draw() const override;
};
