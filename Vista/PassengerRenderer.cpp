/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase PassengerRenderer. Contiene el
    discretizado de curvas de Bézier para los carriles de acceso, la distribución
    en anillos concéntricos de la glorieta, la sincronización de estados con
    Queue y WaitingRoom, la animación de embarque y la resolución iterativa
    de colisiones entre caminantes.

    Autores:
    - Santiago Caicedo Cabrera (202617249) - santiago.caicedo.cabrera@correounivalle.edu.co
    - Gabriela Castaño Castillo (202617194) - gabriela.castano@correounivalle.edu.co
    - Luis Felipe Mosquera Machado (202617429) - luis.felipe.mosquera@correounivalle.edu.co
    - Alonso Javier Diaz Véliz (202616775) - alonso.diaz@correounivalle.edu.co
    - Jesús Rodrigo Arango Arias (202619236) - arango.jesus@correounivalle.edu.co

    Fecha: 8 de diciembre de 2026

    Este es un proyecto del curso FPOO de la Universidad del Valle,
    desarrollado con fines académicos. Puede ser utilizado con fines
    académicos dando los créditos de la autoría.
*/
#include "PassengerRenderer.h"
#include "SceneLayout.h"

// Trae std::sort y std::min.
// Ej: std::min(3.0f, 5.0f) da 3.
#include <algorithm>

// Trae cos(), sin() y sqrt() para el óvalo, la curva y las distancias.
// Ej: sqrt(3 * 3 + 4 * 4) = 5.
#include <cmath>

// Espacio de nombres anónimo: constantes que solo usa este archivo.
// Ej: otro .cpp no puede cambiar PERSON_SIZE.
namespace {

// Tamaño con el que se dibuja cada persona en pantalla.
// Ej: el sprite mide 32 px y se dibuja de 20 px.
const float PERSON_SIZE = 20.0f;

// Radio del "cuerpo" de cada persona para las colisiones.
// Ej: 6.5 -> dos personas no pueden tener sus centros a menos de 13 px.
const float BODY_RADIUS = 6.5f;

// Distancia mínima entre los centros de dos personas.
// Ej: 2 * 6.5 = 13 px.
const float MIN_DISTANCE = 2.0f * BODY_RADIUS;

// Velocidad máxima de una persona en píxeles por segundo.
// Ej: 85 -> en un segundo camina como máximo 85 px.
const float WALK_SPEED = 85.0f;

// Veces que se revisan los choques en cada cuadro (más veces = separación más precisa).
// Ej: 3 pasadas bastan para que nadie quede encimado.
const int COLLISION_PASSES = 5;

// Distancia a su puesto por debajo de la cual una persona se considera quieta.
// Ej: si le falta menos de 0.6 px, ya está esperando.
const float STOP_DISTANCE = 0.6f;

// Distancia entre una fila del camino y la siguiente.
// Ej: 13.5 px, un poco más que el cuerpo de una persona (13 px).
const float ROW_SPACING = 13.5f;

// Personas por fila en el camino y su separación a lo ancho.
// Ej: 3 personas a -16.5, 0 y +16.5 px del centro del camino.
const int PEOPLE_PER_ROW = 3;
const float ROW_OFFSETS[PEOPLE_PER_ROW] = {-16.5f, 0.0f, 16.5f};

// Puntos con los que se recorre la curva del camino.
// Ej: 30 tramos rectos pequeños parecen una curva.
const int CURVE_SAMPLES = 30;

// Altura hasta donde se calculan filas (un poco arriba de la ventana).
// Ej: y = -30 queda fuera de la pantalla; la fila sigue "más allá".
const float LANE_TOP_Y = -30.0f;

// Anillos de la glorieta: radio horizontal, radio vertical y cantidad de puestos de cada uno.
// Ej: el de afuera es más largo, por eso tiene más puestos (49) que el de adentro (31).
const int RING_ROWS = 3;
const float RING_RADII_X[RING_ROWS] = {98.0f, 122.0f, 146.0f};
const float RING_RADII_Y[RING_ROWS] = {47.0f, 65.0f, 83.0f};
const int RING_SLOT_COUNT[RING_ROWS] = {31, 40, 49};

// Óvalo prohibido para los que esperan: el anillo de afuera más el cuerpo de una persona.
// Ej: si un puesto del camino cae dentro de este óvalo, no se usa (ahí pasan los de la glorieta).
const float WAIT_LIMIT_X = RING_RADII_X[RING_ROWS - 1] + MIN_DISTANCE + 3.0f;
const float WAIT_LIMIT_Y = RING_RADII_Y[RING_ROWS - 1] + MIN_DISTANCE + 3.0f;

// Velocidad de giro de la glorieta en radianes por segundo.
// Ej: 0.35 -> da una vuelta completa en unos 18 segundos.
const float RING_SPEED = 0.8f;

// Duración de cada cuadro al caminar y al esperar.
// Ej: caminar es más rápido (0.14 s) que esperar (0.45 s).
const double WALK_SECONDS_PER_FRAME = 0.14;
const double IDLE_SECONDS_PER_FRAME = 0.45;

// Velocidad con la que se acomodan los de la glorieta cuando se abre un hueco (radianes por segundo).
const float SLIDE_SPEED = 0.9f;

// Cantidad de colores que se manejan en los conteos (los ids van de 1 a 5).
const int MAX_COLORS = 10;

// Segundos que tarda una persona en llegar a su bus, y lo que se suma por cada una de la misma tanda.
const float BOARD_SECONDS = 0.9f;
const float BOARD_EXTRA = 0.03f;
const float ROW_MIN_GAP = 13.2f;
const float MAX_PUSH = 3.0f;
const float ENTRY_INTERVAL = 0.08f;
const int STAGE_COUNT = 3;
const float ENTER_BOOST = 2.5f;

// Valor de pi como float.
// Ej: media vuelta = PI radianes.
const float PI = ALLEGRO_PI;

}

// Constructor: guarda las referencias, crea las animaciones y calcula los puestos.
// Ej: la glorieta empieza sin girar (ringAngle = 0) y sin caminantes.
PassengerRenderer::PassengerRenderer(const Queue& queue, const WaitingRoom& waitingRoom,
                                     const SpriteBank& sprites)
    : queue(queue), waitingRoom(waitingRoom), sprites(sprites),
      walkAnimation(SpriteBank::PERSON_FRAMES, WALK_SECONDS_PER_FRAME),
      idleAnimation(SpriteBank::PERSON_FRAMES, IDLE_SECONDS_PER_FRAME), ringAngle(0.0f),
      laneOffset(0) {
    gateTimer[0] = 0.0f;
    gateTimer[1] = 0.0f;
    firstRow = 0;
    // Calcula una sola vez los puestos de espera de los caminos.
    // Ej: no cambian entre niveles porque el fondo es el mismo.
    buildLaneRows();

    // Calcula una sola vez los puestos de la glorieta.
    // Ej: 120 puestos en 3 anillos.
    buildRingSlots();
}

void PassengerRenderer::buildLaneRows() {
    // Puntos que recorren el camino desde la glorieta hacia arriba.
    // Ej: (160, 216), (155, 215)... hasta (78, -60).
    std::vector<float> pathX;
    std::vector<float> pathY;

    // Recorre la curva de Bézier al revés (de t = 1 a t = 0) para empezar en la glorieta.
    // Ej: t = 1 es la entrada a la glorieta y t = 0 el final del tramo recto.
    for (int i = 0; i <= CURVE_SAMPLES; i++) {
        // Valor t de este punto de la curva.
        // Ej: i = 0 -> t = 1; i = 30 -> t = 0.
        const float t = 1.0f - static_cast<float>(i) / CURVE_SAMPLES;

        // Pesos de la fórmula de Bézier cúbica.
        // Ej: con t = 0 solo pesa el primer punto (el final del tramo recto).
        const float u = 1.0f - t;
        const float w0 = u * u * u;
        const float w1 = 3.0f * u * u * t;
        const float w2 = 3.0f * u * t * t;
        const float w3 = t * t * t;

        // Punto de la curva = suma de los 4 puntos de control multiplicados por sus pesos.
        // Ej: con t = 1 da exactamente la entrada (160, 216).
        pathX.push_back(w0 * SceneLayout::LANE_X + w1 * SceneLayout::LANE_CONTROL1_X +
                        w2 * SceneLayout::LANE_CONTROL2_X + w3 * SceneLayout::LANE_END_X);
        pathY.push_back(w0 * SceneLayout::LANE_BEND_Y + w1 * SceneLayout::LANE_CONTROL1_Y +
                        w2 * SceneLayout::LANE_CONTROL2_Y + w3 * SceneLayout::LANE_END_Y);
    }

    // Sigue por el tramo recto subiendo de 4 en 4 píxeles hasta salir de la pantalla.
    // Ej: (78, 116), (78, 112)... (78, -60).
    for (float y = SceneLayout::LANE_BEND_Y - 4.0f; y >= LANE_TOP_Y - 30.0f; y -= 4.0f) {
        pathX.push_back(static_cast<float>(SceneLayout::LANE_X));
        pathY.push_back(y);
    }

        // Guarda el camino completo como una lista de puntos, cada uno con su distancia acumulada
    // desde la entrada de la glorieta. Así cualquiera puede ubicarse "a 50 px de la entrada"
    // siguiendo la curva, en vez de ir en línea recta.
    // Ej: el punto de la entrada tiene dist 0 y el final del camino tiene dist ~324.
    lanePath.clear();

    // Distancia recorrida hasta el punto actual.
    // Ej: empieza en 0 y en cada punto suma lo que mide el tramo anterior.
    float accumulated = 0.0f;

    for (std::size_t i = 0; i < pathX.size(); i++) {
        // Desde el segundo punto en adelante, suma el largo del tramo que acaba de recorrer.
        // Ej: del punto (160, 216) al (155, 215) suma sqrt(5*5 + 1*1) = 5.1 px.
        if (i > 0) {
            const float sx = pathX[i] - pathX[i - 1];
            const float sy = pathY[i] - pathY[i - 1];
            accumulated += std::sqrt(sx * sx + sy * sy);
        }

        // Dirección del camino en este punto: se usa el tramo que sigue.
        // En el último punto no hay tramo siguiente, así que se usa el anterior.
        // Ej: en el tramo recto que sube, la dirección es (0, -4).
        const std::size_t a = (i + 1 < pathX.size()) ? i : i - 1;
        const float tx = pathX[a + 1] - pathX[a];
        const float ty = pathY[a + 1] - pathY[a];
        const float tl = std::sqrt(tx * tx + ty * ty);

        // Arma el punto: su posición, su distancia acumulada y la "normal"
        // (la dirección perpendicular al camino, que sirve para correr a la gente a lo ancho).
        // Ej: en el tramo recto vertical la normal es (1, 0), o sea, hacia la derecha.
        PathPoint pt;
        pt.x = pathX[i];
        pt.y = pathY[i];
        pt.dist = accumulated;
        pt.normalX = tl > 0.0f ? -ty / tl : 1.0f;
        pt.normalY = tl > 0.0f ? tx / tl : 0.0f;
        lanePath.push_back(pt);
    }

    // Calcula a qué distancia de la entrada va cada fila de personas.
    // Normalmente una fila está 13.5 px después de la anterior (ROW_SPACING), pero en la curva
    // la gente del lado de adentro queda más apretada, entonces se abre la fila un poquito
    // hasta que nadie quede encimado.
    // Ej: en el tramo recto las filas están a 0, 13.5, 27, 40.5...; en la curva, a un poco más.
    rowTable.clear();
    rowTable.push_back(0.0f);   // La fila 0 es la que está pegada a la entrada.
    while (rowTable.back() < lanePath.back().dist) {
        // Primero se prueba con la separación normal.
        float next = rowTable.back() + ROW_SPACING;

        // Si así quedan encimados, se aleja medio píxel a la vez hasta que quepan
        // (sin pasarse del final del camino, para no quedar en un ciclo infinito).
        // Ej: 13.5 -> 14.0 -> 14.5 hasta que la distancia mínima entre personas sea >= 13.2 px.
        while (next < lanePath.back().dist && rowsTooClose(rowTable.back(), next)) {
            next += 0.5f;
        }
        rowTable.push_back(next);
    }

    // Busca cuál es la primera fila donde se puede esperar: la primera que queda
    // COMPLETAMENTE fuera de la glorieta (las anteriores quedan dentro del óvalo,
    // por ahí pasan los que van a entrar y los que giran).
    // Ej: si las filas 0, 1 y 2 caen dentro del óvalo, firstRow = 3.
    firstRow = 0;
    for (std::size_t k = 0; k < rowTable.size(); k++) {
        // Se revisa cada uno de los 3 puestos de la fila (izquierda, centro, derecha).
        bool insideRing = false;
        for (float offset : ROW_OFFSETS) {
            // Posición del puesto en el camino izquierdo.
            // Ej: fila a 40.5 px de la entrada, corrida 16.5 px a un lado.
            float px, py;
            lanePoint(rowTable[k], offset, 0, px, py);

            // Fórmula del óvalo: (dx / rx)^2 + (dy / ry)^2 < 1 significa "adentro".
            // Ej: el centro de la glorieta da 0 (adentro); un punto lejos da más de 1.
            const float ex = (px - SceneLayout::RING_CENTER_X) / WAIT_LIMIT_X;
            const float ey = (py - SceneLayout::RING_CENTER_Y) / WAIT_LIMIT_Y;
            if (ex * ex + ey * ey < 1.0f) {
                insideRing = true;
            }
        }

        // La primera fila totalmente afuera es donde empieza la espera; ya no se sigue buscando.
        if (!insideRing) {
            firstRow = static_cast<int>(k);
            break;
        }
    }

    // Guarda las filas de espera que se ven en pantalla: desde firstRow hacia arriba,
    // hasta que una fila quede por encima de la ventana.
    // Ej: si caben 19 filas visibles, hay 19 * 3 = 57 puestos de espera por camino.
    laneRows.clear();
    for (std::size_t k = static_cast<std::size_t>(firstRow); k < rowTable.size(); k++) {
        // Centro de la fila (lateral 0) en el camino izquierdo.
        LaneRow row;
        lanePoint(rowTable[k], 0.0f, 0, row.x, row.y);

        // Si la fila ya quedó fuera de la pantalla por arriba, se terminó el camino.
        // Ej: no tiene sentido guardar filas en y = -200.
        if (row.y < LANE_TOP_Y) {
            break;
        }

        // Se guarda la fila con su distancia a la entrada, que es lo que realmente se usa
        // para ubicar a las personas (la normal queda fija porque ya no se usa).
        row.normalX = 1.0f;
        row.normalY = 0.0f;
        row.dist = rowTable[k];
        laneRows.push_back(row);
    }
}

float PassengerRenderer::rowDist(int k) const {
    const int last = static_cast<int>(rowTable.size()) - 1;
    if (k <= last) {
        return rowTable[k];
    }
    return rowTable[last] + (k - last) * ROW_SPACING;
}

bool PassengerRenderer::rowsTooClose(float distA, float distB) const {
    for (float offsetA : ROW_OFFSETS) {
        float ax, ay;
        lanePoint(distA, offsetA, 0, ax, ay);
        for (float offsetB : ROW_OFFSETS) {
            float bx, by;
            lanePoint(distB, offsetB, 0, bx, by);
            const float dx = ax - bx;
            const float dy = ay - by;
            if (dx * dx + dy * dy < ROW_MIN_GAP * ROW_MIN_GAP) {
                return true;
            }
        }
    }
    return false;
}

void PassengerRenderer::lanePoint(float pos, float lateral, int lane, float& x, float& y) const {
    if (pos <= lanePath.front().dist) {
        x = lanePath.front().x + lanePath.front().normalX * lateral;
        y = lanePath.front().y + lanePath.front().normalY * lateral;
    } else if (pos >= lanePath.back().dist) {
        x = lanePath.back().x + lanePath.back().normalX * lateral;
        y = lanePath.back().y + lanePath.back().normalY * lateral;
    } else {
        std::size_t lo = 0;
        std::size_t hi = lanePath.size() - 1;
        while (hi - lo > 1) {
            const std::size_t mid = (lo + hi) / 2;
            if (lanePath[mid].dist <= pos) lo = mid; else hi = mid;
        }
        const PathPoint& a = lanePath[lo];
        const PathPoint& b = lanePath[hi];
        const float span = b.dist - a.dist;
        const float t = span > 0.0f ? (pos - a.dist) / span : 0.0f;
        const float nx = a.normalX + (b.normalX - a.normalX) * t;
        const float ny = a.normalY + (b.normalY - a.normalY) * t;
        x = a.x + (b.x - a.x) * t + nx * lateral;
        y = a.y + (b.y - a.y) * t + ny * lateral;
    }
    if (lane == 1) {
        x = SceneLayout::WIDTH - x;
    }
}

void PassengerRenderer::joinRing(Walker& walker) const {
    const float dx = walker.x - SceneLayout::RING_CENTER_X;
    const float dy = walker.y - SceneLayout::RING_CENTER_Y;
    const float entryAngle = std::atan2(dy / RING_RADII_Y[RING_ROWS - 1],
                                        dx / RING_RADII_X[RING_ROWS - 1]);
    const RingSlot& slot = ringSlots[walker.ringSlot];
    const float slotAngle = PI / 2.0f + slot.baseAngle + ringAngle;

    float lag = entryAngle - slotAngle;
    while (lag > PI) lag -= 2.0f * PI;
    while (lag <= -PI) lag += 2.0f * PI;
    if (std::fabs(lag) < 0.001f) {
        lag = 0.001f;
    }

    const float c = std::cos(entryAngle);
    const float s = std::sin(entryAngle);
    walker.startRx = std::fabs(c) > 0.05f ? dx / c : RING_RADII_X[RING_ROWS - 1];
    walker.startRy = std::fabs(s) > 0.05f ? dy / s : RING_RADII_Y[RING_ROWS - 1];
    walker.lag = 0.0f;
    walker.lagStart = 0.0f;
    walker.slot = walker.ringSlot;
    walker.inRing = true;
    walker.entering = false;
    walker.moving = true;
}

void PassengerRenderer::buildRingSlots() {
    // Recorre los 3 anillos de la glorieta.
    // Ej: ring = 0 (adentro), 1 (medio), 2 (afuera).
    for (int ring = 0; ring < RING_ROWS; ring++) {
        // Ángulo entre dos puestos seguidos de este anillo.
        // Ej: anillo de afuera: 2 * PI / 49 = 0.128 radianes.
        const float step = 2.0f * PI / RING_SLOT_COUNT[ring];

        // Crea cada puesto del anillo.
        // Ej: 49 puestos en el anillo de afuera.
        for (int k = 0; k < RING_SLOT_COUNT[ring]; k++) {
            // Ángulo de partida, corrido un tercio de paso por anillo para que no queden alineados.
            // Ej: el anillo del medio arranca 1/3 de paso después que el de adentro.
            RingSlot slot;
            slot.ring = ring;
            slot.baseAngle = (k + ring / 3.0f) * step;
            ringSlots.push_back(slot);
        }
    }

    // Ordena los puestos por ángulo: primero los que están frente al embarque.
    // Ej: así la persona 0 de la glorieta siempre queda junto al paso peatonal.
    std::sort(ringSlots.begin(), ringSlots.end(),
              [](const RingSlot& a, const RingSlot& b) { return a.baseAngle < b.baseAngle; });
}

void PassengerRenderer::targetOf(const Walker& walker, float& x, float& y) const {
    // Si el caminante está en la glorieta, su puesto gira con ella.
    // Ej: el puesto 0 con ringAngle = 0 está abajo, frente al embarque.
    if (walker.inRing) {
        // Puesto de la glorieta que le toca.
        // Ej: slot 10 -> anillo 1, ángulo de partida 0.47.
        const RingSlot& slot = ringSlots[walker.slot];

        // Ángulo actual: abajo (PI / 2) + su ángulo de partida + lo que ha girado la glorieta.
        // Si se está acomodando, se le suma el desfase que le falta recorrer.
        const float angle = PI / 2.0f + slot.baseAngle + ringAngle + walker.lag;

        // Radios del óvalo; mientras se acomoda pasa poco a poco de su anillo anterior al nuevo.
        float radiusX = RING_RADII_X[slot.ring];
        float radiusY = RING_RADII_Y[slot.ring];
        if (walker.lag != 0.0f) {
            const float t = walker.lag / walker.lagStart;
            radiusX += (walker.startRx - radiusX) * t;
            radiusY += (walker.startRy - radiusY) * t;
        }

        // Punto del óvalo: centro + radio * coseno (x) y centro + radio * seno (y).
        x = SceneLayout::RING_CENTER_X + radiusX * std::cos(angle);
        y = SceneLayout::RING_CENTER_Y + radiusY * std::sin(angle);
        return;
    }

    // Si espera en un camino: fila y puesto a lo ancho que le tocan.
    // Ej: slot 7 -> fila 2, puesto 1 (el del centro).
    const LaneRow& row = laneRows[walker.slot / PEOPLE_PER_ROW];
    const float offset = ROW_OFFSETS[walker.slot % PEOPLE_PER_ROW];

    // Calcula la posición siguiendo la curva del camino (no en línea recta).
    // row.dist es qué tan lejos de la entrada está la fila, y offset cuánto se corre a lo ancho.
    // lanePoint ya se encarga de la curva y también del espejo del camino derecho.
    // Ej: fila a 40.5 px de la entrada, corrimiento 16.5 -> un punto sobre la curva, a un lado.
    lanePoint(row.dist, offset, walker.lane, x, y);
}

void PassengerRenderer::syncWithModel(const ParkingRenderer* parkingView) {
    // Cómo estaba todo antes de este cambio.
    const std::vector<Walker> old = walkers;
    const std::vector<Group> oldQueue = lastQueue;
    const int oldOffset = laneOffset;

    // Fila estática de ahora.
    std::vector<Group> nowQueue;
    for (const Passager& group : queue.getPassengers()) {
        nowQueue.push_back({group.getColor(), group.getGroupAmount()});
    }

    if (parkingView == nullptr) {
        // Nivel nuevo: se empieza de cero.
        boarders.clear();
        ringAngle = 0.0f;
        laneOffset = 0;
        gateTimer[0] = 0.0f;
        gateTimer[1] = 0.0f;
    } else {
        // Cada grupo que salió completo de la fila cambia el turno de los caminos;
        // se suma para que los que siguen esperando no cambien de camino.
        const int goneGroups = static_cast<int>(oldQueue.size()) - static_cast<int>(nowQueue.size());
        if (goneGroups > 0) {
            laneOffset += goneGroups;
        }
    }
    lastQueue = nowQueue;

    // Borra los caminantes anteriores y los crea de nuevo leyendo el modelo.
    walkers.clear();
    // Número de la persona dentro de la glorieta (0 es la del embarque).
    // Ej: va de 0 a 119.
    int index = 0;

    // Crea un caminante por cada persona de la fila rotatoria.
    // Ej: [azul 8, rosado 16...] -> 8 caminantes azules, 16 rosados...
    for (const Passager& group : waitingRoom.getSeats()) {
        for (int p = 0; p < group.getGroupAmount(); p++) {
            // Si ya no hay puestos en la glorieta, los demás no se dibujan aquí.
            // Ej: no pasa con capacidad 120 y 120 puestos.
            if (index >= static_cast<int>(ringSlots.size())) {
                break;
            }

            // Arma el caminante de la glorieta con su puesto.
            // Ej: {color 2, puesto 5, en la glorieta}.
            Walker walker;
            walker.color = group.getColor();
            walker.frameOffset = index;
            walker.inRing = true;
            walker.slot = index;
            walker.lane = 0;
            walker.moving = true;
            walker.lag = 0.0f;
            walker.lagStart = 0.0f;
            walker.startRx = 0.0f;
            walker.startRy = 0.0f;
            walker.pos = 0.0f;
            walker.lateral = 0.0f;
            // Aparece directamente en su puesto.
            // Ej: no empieza encimado con nadie.
            targetOf(walker, walker.x, walker.y);
            walkers.push_back(walker);
            index++;
        }
    }

    // Puestos de espera que caben en cada camino.
    // Ej: 20 filas x 3 = 60 puestos.
    const int capacity = static_cast<int>(laneRows.size()) * PEOPLE_PER_ROW;

    // Personas ya ubicadas en el camino izquierdo (0) y en el derecho (1).
    // Ej: {10, 8}.
    int filled[2] = {0, 0};

    // Número del grupo dentro de la fila estática.
    // Ej: el grupo 0 va al camino izquierdo y el 1 al derecho.
    int groupIndex = 0;

    // Crea caminantes para los grupos de la fila estática mientras quepan en pantalla.
    // Ej: [rojo 16, verde 8, azul 24...].
    for (const Passager& group : queue.getPassengers()) {
        // Si los dos caminos ya están llenos, no hace falta seguir.
        // Ej: el resto de la fila está "fuera de la pantalla".
        if (filled[0] >= capacity && filled[1] >= capacity) {
            break;
        }

        // Los grupos se alternan entre los dos caminos.
        // Ej: grupo 4 -> izquierda; grupo 5 -> derecha.
        const int lane = (groupIndex + laneOffset) % 2;

        // Crea un caminante por persona mientras quepa en su camino.
        // Ej: un grupo de 16 en un camino con 5 puestos libres: se crean 5.
        for (int p = 0; p < group.getGroupAmount() && filled[lane] < capacity; p++) {
            // Arma el caminante que espera en el camino.
            // Ej: {color 4, camino 1, puesto 7}.
            Walker walker;
            walker.color = group.getColor();
            walker.frameOffset = filled[lane] + lane;
            walker.inRing = false;
            walker.slot = filled[lane];
            walker.lane = lane;
            walker.moving = false;
            walker.lag = 0.0f;
            walker.lagStart = 0.0f;
            walker.startRx = 0.0f;
            walker.startRy = 0.0f;

            // Aparece directamente en su puesto de espera.
            // Ej: la fila de adelante queda pegada al borde de la glorieta.
            targetOf(walker, walker.x, walker.y);
            walkers.push_back(walker);
            filled[lane]++;
        }

        // Pasa al siguiente grupo.
        // Ej: groupIndex de 4 a 5.
                groupIndex++;
    }

        // Sin parqueadero dibujado es un nivel nuevo: no hay nada que animar.
    if (parkingView == nullptr) {
        return;
    }

    // Cuántas personas pasaron de la fila estática a la glorieta (siempre las primeras de la fila).
    int entering = 0;
    for (const Group& group : oldQueue) {
        entering += group.amount;
    }
    for (const Group& group : nowQueue) {
        entering -= group.amount;
    }

    // Posiciones de antes de los que esperaban en cada camino, por puesto.
    std::vector<std::size_t> oldLane[2];
    for (std::size_t i = 0; i < old.size(); i++) {
        if (!old[i].inRing && !old[i].entering) {
            oldLane[old[i].lane].push_back(i);
        }
    }

    // Lista de todos los que estaban en la glorieta, seguidos de los que entraron desde los caminos.
    std::vector<Walker> combined;
    for (const Walker& walker : old) {
        if (walker.inRing || walker.entering) {
            combined.push_back(walker);
        }
    }
    int takenFromLane[2] = {0, 0};
    for (std::size_t g = 0; g < oldQueue.size() && entering > 0; g++) {
        const int lane = (static_cast<int>(g) + oldOffset) % 2;
        for (int p = 0; p < oldQueue[g].amount && entering > 0; p++) {
            Walker walker;
            walker.color = oldQueue[g].color;
            walker.frameOffset = takenFromLane[lane];
            walker.inRing = false;
            walker.inRing = false;
            walker.entering = true;
            walker.slot = takenFromLane[lane];
            walker.slot = takenFromLane[lane];
            walker.lane = lane;
            walker.moving = true;
            walker.lag = 0.0f;
            walker.lagStart = 0.0f;
            walker.startRx = 0.0f;
            walker.startRy = 0.0f;

            // Sale de donde estaba esperando; si no se veía, aparece por arriba del camino.
            if (walker.slot < static_cast<int>(oldLane[lane].size())) {
                const Walker& before = old[oldLane[lane][walker.slot]];
                walker.x = before.x;
                walker.y = before.y;
                walker.pos = before.pos;
                walker.lateral = before.lateral;
            } else {
                walker.pos = rowDist(firstRow + walker.slot / PEOPLE_PER_ROW);
                walker.lateral = ROW_OFFSETS[walker.slot % PEOPLE_PER_ROW];
                lanePoint(walker.pos, walker.lateral, lane, walker.x, walker.y);
            }

            combined.push_back(walker);
            takenFromLane[lane]++;
            entering--;
        }
    }

    // Cuántos de cada color quedaron en la glorieta y cuántos había en la lista.
    int inRingNow[MAX_COLORS] = {0};
    int inCombined[MAX_COLORS] = {0};
    std::size_t ringCount = 0;
    for (const Walker& walker : walkers) {
        if (walker.inRing && walker.color >= 0 && walker.color < MAX_COLORS) {
            inRingNow[walker.color]++;
            ringCount++;
        }
    }
    for (const Walker& walker : combined) {
        if (walker.color >= 0 && walker.color < MAX_COLORS) {
            inCombined[walker.color]++;
        }
    }

    // Los que sobran de cada color subieron a un bus (los primeros de ese color en la fila).
    int toBoard[MAX_COLORS] = {0};
    for (int color = 0; color < MAX_COLORS; color++) {
        toBoard[color] = std::max(0, inCombined[color] - inRingNow[color]);
    }
    std::vector<Walker> staying;
    std::vector<Walker> boarding;
    for (const Walker& walker : combined) {
        if (walker.color >= 0 && walker.color < MAX_COLORS && toBoard[walker.color] > 0) {
            toBoard[walker.color]--;
            boarding.push_back(walker);
        } else {
            staying.push_back(walker);
        }
    }

    // Los que se quedan en la glorieta conservan el orden: cada uno se acomoda a su nuevo puesto.
    for (std::size_t i = 0; i < ringCount && i < staying.size(); i++) {
        const Walker& from = staying[i];
        Walker& to = walkers[i];
        if (from.color != to.color) {
            continue;
        }
        to.frameOffset = from.frameOffset;

        // Si ya estaba en su puesto de la glorieta, se desliza por el óvalo hasta el nuevo.
        float fromX, fromY;
        bool settled = false;
        if (from.inRing) {
            targetOf(from, fromX, fromY);
            const float dx = fromX - from.x;
            const float dy = fromY - from.y;
            settled = std::sqrt(dx * dx + dy * dy) < 4.0f;
        }

        if (settled) {
            const RingSlot& oldSlot = ringSlots[from.slot];
            const float oldAngle = PI / 2.0f + oldSlot.baseAngle + ringAngle + from.lag;
            float oldRx = RING_RADII_X[oldSlot.ring];
            float oldRy = RING_RADII_Y[oldSlot.ring];
            if (from.lag != 0.0f) {
                const float t = from.lag / from.lagStart;
                oldRx += (from.startRx - oldRx) * t;
                oldRy += (from.startRy - oldRy) * t;
            }
            const float newAngle = PI / 2.0f + ringSlots[to.slot].baseAngle + ringAngle;

            // Diferencia de ángulo, siempre por el camino más corto.
            float lag = oldAngle - newAngle;
            while (lag > PI) lag -= 2.0f * PI;
            while (lag <= -PI) lag += 2.0f * PI;

            if (false && std::fabs(lag) > 0.001f) {
                to.lag = lag;
                to.lagStart = lag;
                to.startRx = oldRx;
                to.startRy = oldRy;
                targetOf(to, to.x, to.y);
                to.moving = true;
            }
        } else if (from.inRing) {
            to.x = from.x;
            to.y = from.y;
        } else {
            to.x = from.x;
            to.y = from.y;
            to.pos = from.pos;
            to.lateral = from.lateral;
            to.lane = from.lane;
            to.inRing = false;
            to.entering = true;
            to.ringSlot = static_cast<int>(i);
            to.moving = true;
        }
    }

    // Los de los caminos avanzan: el que estaba en el puesto n + k pasa al n.
        for (Walker& walker : walkers) {
        // Los de la glorieta y los que van a entrar no se tocan aquí.
        if (walker.inRing || walker.entering) {
            continue;
        }

        // Puesto donde estaba antes esta persona en su camino.
        // Ej: si salieron 3, el que estaba en el puesto 5 ahora ocupa el 2.
        const std::size_t before = static_cast<std::size_t>(walker.slot + takenFromLane[walker.lane]);

        if (before < oldLane[walker.lane].size()) {
            // Ya se veía: sigue desde donde estaba, con su posición en el camino.
            const Walker& ahead = old[oldLane[walker.lane][before]];
            walker.x = ahead.x;
            walker.y = ahead.y;
            walker.pos = ahead.pos;
            walker.lateral = ahead.lateral;
        } else {
            // No se veía (estaba fuera de pantalla): entra por arriba del camino.
            walker.pos = rowDist(firstRow + static_cast<int>(before) / PEOPLE_PER_ROW);
            walker.lateral = ROW_OFFSETS[static_cast<int>(before) % PEOPLE_PER_ROW];
            lanePoint(walker.pos, walker.lateral, walker.lane, walker.x, walker.y);
        }
    }

    // Los que suben caminan desde donde estaban hasta el puesto de su bus.
    int boardedOfColor[MAX_COLORS] = {0};
    for (const Walker& walker : boarding) {
        int slot = 0;
        if (!parkingView->slotOfColor(walker.color, slot)) {
            continue;
        }
        Boarder boarder;
        boarder.startX = walker.x;
        boarder.startY = walker.y;
        boarder.targetX = SceneLayout::SLOT_X[slot] + SceneLayout::SLOT_WIDTH / 2.0f;
        boarder.targetY = SceneLayout::SLOT_Y + SceneLayout::SLOT_HEIGHT / 2.0f + PERSON_SIZE * 0.4f;
        boarder.color = walker.color;
        boarder.frameOffset = walker.frameOffset;
        boarder.elapsed = 0.0f;
        boarder.duration = BOARD_SECONDS + BOARD_EXTRA * boardedOfColor[walker.color];
        boardedOfColor[walker.color]++;
        boarders.push_back(boarder);
    }
}

void PassengerRenderer::update(double seconds) {
    // Avanza las dos animaciones.
    // Ej: caminar cambia de cuadro cada 0.14 s y esperar cada 0.45 s.
    walkAnimation.update(seconds);
    idleAnimation.update(seconds);

    // Gira la glorieta en contra del reloj (el ángulo baja).
    // Ej: en 1 segundo baja 0.35 radianes.
    ringAngle -= RING_SPEED * static_cast<float>(seconds);

    // Mantiene el ángulo entre -2*PI y 0.
    // Ej: -6.4 pasa a ser -0.12 (una vuelta después).
    if (ringAngle < -2.0f * PI) {
        ringAngle += 2.0f * PI;
    }

    // Lo máximo que puede caminar una persona en este cuadro.
    // Ej: 85 px/s * 0.016 s = 1.4 px.
    const float maxStep = WALK_SPEED * static_cast<float>(seconds);

    // Lista de los que ya les tocó entrar a la glorieta, uno por camino (0 = izquierdo, 1 = derecho).
    // Ej: pending[0] = {12, 15, 18} -> tres personas esperando entrar por el camino izquierdo.
    std::vector<std::size_t> pending[2];

    // El "torniquete" de cada entrada cuenta hacia atrás; cuando llega a 0, puede pasar otro.
    // Ej: ENTRY_INTERVAL = 0.16 -> pasa una persona cada 0.16 segundos.
    for (int lane = 0; lane < 2; lane++) {
        gateTimer[lane] = std::max(0.0f, gateTimer[lane] - static_cast<float>(seconds));
    }

    // Junta a los que van a entrar, separados por camino.
    for (std::size_t i = 0; i < walkers.size(); i++) {
        if (!walkers[i].inRing && walkers[i].entering) {
            pending[walkers[i].lane].push_back(i);
        }
    }

    for (int lane = 0; lane < 2; lane++) {
        // Los ordena como estaban en la fila (el de menor puesto de la glorieta va primero).
        // Ej: así entra primero el que estaba de primero en la fila.
        std::sort(pending[lane].begin(), pending[lane].end(), [this](std::size_t a, std::size_t b) {
            return walkers[a].ringSlot < walkers[b].ringSlot;
        });

        // Si el primero ya llegó a la entrada y el torniquete está libre, se mete a la glorieta.
        // Ej: pos <= 0.6 significa que está a menos de 0.6 px de la entrada.
        if (!pending[lane].empty() && gateTimer[lane] <= 0.0f &&
            walkers[pending[lane].front()].pos <= 0.6f) {
            const Walker& front = walkers[pending[lane].front()];
            const float entryAngle = std::atan2((front.y - SceneLayout::RING_CENTER_Y) / RING_RADII_Y[RING_ROWS - 1], (front.x - SceneLayout::RING_CENTER_X) / RING_RADII_X[RING_ROWS - 1]);
            const float slotAngle = PI / 2.0f + ringSlots[front.ringSlot].baseAngle + ringAngle;
            float gap = entryAngle - slotAngle;
            while (gap > PI) gap -= 2.0f * PI;
            while (gap <= -PI) gap += 2.0f * PI;
            if (std::fabs(gap) < 1.2f) {
            joinRing(walkers[pending[lane].front()]);
            gateTimer[lane] = ENTRY_INTERVAL;
            pending[lane].erase(pending[lane].begin());
            }
        }
    }

    // Cada uno de los que van a entrar hace cola en su propia columna (izquierda, centro o derecha),
    // así nadie se cruza con el de al lado.
    // entryRow = en qué fila de su columna le toca; entryColumn = cuál de las 3 columnas.
    // rowShift = cuántas filas se corren hacia adelante los que esperan atrás.
    std::vector<int> entryRow(walkers.size(), 0);
    std::vector<int> pendingRank(walkers.size(), 1000);
    std::vector<int> entryColumn(walkers.size(), 0);
    int rowShift[2] = {0, 0};
    for (int lane = 0; lane < 2; lane++) {
        // Cuántos hay ya en cada columna.
        // Ej: {2, 1, 3} -> 2 en la izquierda, 1 en el centro, 3 en la derecha.
        int columnLength[PEOPLE_PER_ROW] = {0, 0, 0};

        int rankCounter = 0;
        for (std::size_t index : pending[lane]) {
            pendingRank[index] = rankCounter++;
            // Columna más cercana a donde ya está parado.
            // Ej: lateral -16.5 -> columna 0, lateral 0 -> columna 1, lateral 16.5 -> columna 2.
            int column = static_cast<int>(std::lround((walkers[index].lateral - ROW_OFFSETS[0]) /
                                                      (ROW_OFFSETS[1] - ROW_OFFSETS[0])));
            column = std::max(0, std::min(PEOPLE_PER_ROW - 1, column));

            // Se pone al final de la cola de su columna.
            entryColumn[index] = column;
            entryRow[index] = columnLength[column]++;
        }

        // La columna más larga decide cuánto se corren los de atrás.
        int longest = 0;
        for (int length : columnLength) {
            longest = std::max(longest, length);
        }
        rowShift[lane] = longest;
    }
    // Mueve a cada caminante hacia su puesto.
    // Ej: si el puesto se corrió 1 px (porque la glorieta giró), camina 1 px.
    for (Walker& walker : walkers) {
    // Número de este caminante dentro de la lista (se usa para buscar su fila y columna).
        const std::size_t index = static_cast<std::size_t>(&walker - &walkers[0]);
    // Los de la glorieta que se están acomodando recorren el óvalo hasta su puesto.
        if (walker.inRing && walker.lag != 0.0f) {
            const float slide = SLIDE_SPEED * static_cast<float>(seconds);
            if (walker.lag > slide) {
                walker.lag -= slide;
            } else if (walker.lag < -slide) {
                walker.lag += slide;
            } else {
                walker.lag = 0.0f;
            }
            targetOf(walker, walker.x, walker.y);
            walker.moving = true;
            continue;
        }

        // Los que están en un camino avanzan SIGUIENDO el camino: conservan el orden de la fila,
        // no cortan la curva y no atraviesan a nadie.
        if (!walker.inRing) {
            float wantPos;       // A qué distancia de la entrada debería estar.
            float wantLateral;   // Cuánto debería correrse a lo ancho del camino.

            if (walker.entering) {
                // Va a entrar: hace cola frente a la entrada, en su columna (el primero pegado a ella).
                wantPos = pendingRank[index] < STAGE_COUNT ? rowDist(pendingRank[index]) : rowDist(firstRow + entryRow[index]);
                wantLateral = ROW_OFFSETS[entryColumn[index]];
            } else {
                // Solo espera: su puesto normal, corrido hacia adelante detrás de los que van a entrar.
                wantPos = rowDist(firstRow + walker.slot / PEOPLE_PER_ROW + rowShift[walker.lane]);
                wantLateral = ROW_OFFSETS[walker.slot % PEOPLE_PER_ROW];
            }

            // Avanza por el camino hacia su puesto sin pasarse de la velocidad máxima.
            // Ej: le faltan 20 px y puede 1.4 -> avanza 1.4.
            const float movePos = std::min(std::fabs(wantPos - walker.pos), walker.entering ? maxStep * ENTER_BOOST : maxStep);
            walker.pos += (wantPos > walker.pos ? movePos : -movePos);

            // Se corre a lo ancho del camino, más despacio.
            const float moveSide = std::min(std::fabs(wantLateral - walker.lateral), maxStep * 0.6f);
            walker.lateral += (wantLateral > walker.lateral ? moveSide : -moveSide);

            // Si se movió, camina; si no, está esperando.
            walker.moving = (movePos > 0.0f || moveSide > 0.0f);

            // Calcula dónde queda en pantalla siguiendo la curva, y pasa al siguiente.
            lanePoint(walker.pos, walker.lateral, walker.lane, walker.x, walker.y);
            continue;
        }

        // Puesto donde debería estar ahora.
        // Ej: (200, 260).
        float targetX, targetY;
        targetOf(walker, targetX, targetY);

        // Distancia que le falta para llegar.
        // Ej: de (198, 260) a (200, 260) faltan 2 px.
        const float dx = targetX - walker.x;
        const float dy = targetY - walker.y;
        const float distance = std::sqrt(dx * dx + dy * dy);

        // Si ya está prácticamente en su puesto, se queda quieto (esperando).
        // Ej: le faltan 0.3 px -> no se mueve.
        if (distance < STOP_DISTANCE) {
            walker.moving = false;
            continue;
        }

        // Avanza hacia el puesto sin pasarse de la velocidad máxima.
        // Ej: le faltan 2 px pero solo puede 1.4 -> avanza 1.4.
        const float step = std::min(distance, maxStep * 2.5f);
        walker.x += dx / distance * step;
        walker.y += dy / distance * step;
        walker.moving = true;
    }

    // Separa a los que quedaron chocando después de moverse.
    // Ej: nadie atraviesa a nadie, como si fueran cuerpos sólidos.
    resolveCollisions();

    // Los que suben a un bus avanzan hacia él y desaparecen al llegar.
    for (Boarder& boarder : boarders) {
        boarder.elapsed += static_cast<float>(seconds);
    }
    boarders.erase(std::remove_if(boarders.begin(), boarders.end(),
                                  [](const Boarder& b) { return b.elapsed >= b.duration; }),
                   boarders.end());
}

void PassengerRenderer::resolveCollisions() {
    // Repite la revisión varias veces: separar a dos puede acercar a otros.
    // Ej: 3 pasadas por cuadro.
    for (int pass = 0; pass < COLLISION_PASSES; pass++) {
        // Revisa cada pareja de caminantes una sola vez (i con j, j mayor que i).
        // Ej: con 4 caminantes se revisan (0,1) (0,2) (0,3) (1,2) (1,3) (2,3).
        for (std::size_t i = 0; i < walkers.size(); i++) {
            for (std::size_t j = i + 1; j < walkers.size(); j++) {
                // Diferencia de posición entre los dos.
                // Ej: A en (100, 100) y B en (108, 100) -> dx = 8, dy = 0.
                float dx = walkers[j].x - walkers[i].x;
                float dy = walkers[j].y - walkers[i].y;

                // Los que van por un camino, o los de la glorieta que se están acomodando en su puesto,
                // siguen una ruta fija: no los empuja nadie, solo ellos empujan a los demás.
                // Ej: una persona que espera en el camino no se sale de su fila porque otra la roce.
                const bool fixedI = !walkers[i].inRing || walkers[i].lag != 0.0f;
                const bool fixedJ = !walkers[j].inRing || walkers[j].lag != 0.0f;

                // Si los dos van por ruta fija, no se empujan entre ellos.
                if (fixedI && fixedJ) {
                    continue;
                }

                // Si están lejos (más de la distancia mínima), no hay choque.
                // Ej: se compara al cuadrado para no calcular la raíz si no hace falta.
                const float distanceSquared = dx * dx + dy * dy;
                if (distanceSquared >= MIN_DISTANCE * MIN_DISTANCE) {
                    continue;
                }

                // Distancia real entre los dos centros.
                // Ej: sqrt(64) = 8 px.
                float distance = std::sqrt(distanceSquared);

                // Si están exactamente en el mismo punto, se elige una dirección cualquiera.
                // Ej: se separan hacia los lados.
                if (distance < 0.001f) {
                    dx = 1.0f;
                    dy = 0.0f;
                    distance = 1.0f;
                }

                // Cuánto se corre. Si uno va por ruta fija, el otro se corre todo lo que falta;
                // si no, se reparte entre los dos. Se limita a MAX_PUSH para que el empujón
                // sea suave (se hacen a un lado, no salen disparados).
                // Ej: deben estar a 13 px y están a 8 -> faltan 5, pero se corre como máximo 1.5.
                const float push = std::min(MAX_PUSH, (fixedI || fixedJ) ? (MIN_DISTANCE - distance)
                                                                         : (MIN_DISTANCE - distance) / 2.0f);

                // Dirección que va del primero al segundo (vector unitario).
                // Ej: (8, 0) / 8 = (1, 0).
                const float nx = dx / distance;
                const float ny = dy / distance;

                // Solo se corre el que no sigue una ruta fija.
                // Ej: si i espera en el camino y j viene de la glorieta, solo se corre j.
                if (!fixedI) {
                    walkers[i].x -= nx * push;
                    walkers[i].y -= ny * push;
                }
                if (!fixedJ) {
                    walkers[j].x += nx * push;
                    walkers[j].y += ny * push;
                }
            }
        }
    }
}

void PassengerRenderer::draw() const {
    // Lista de punteros a los caminantes para ordenarlos sin copiarlos.
    // Ej: 240 punteros.
    std::vector<const Walker*> ordered;
    for (const Walker& walker : walkers) {
        ordered.push_back(&walker);
    }

    // Ordena de arriba (y pequeño) a abajo (y grande).
    // Ej: la persona en y = 200 se dibuja antes que la de y = 250, que queda delante.
    std::sort(ordered.begin(), ordered.end(),
              [](const Walker* a, const Walker* b) { return a->y < b->y; });

    // Cuadro actual de cada animación.
    // Ej: caminar en el cuadro 2 y esperar en el cuadro 0.
    const int walkFrame = walkAnimation.getFrame();
    const int idleFrame = idleAnimation.getFrame();

    // Dibuja cada caminante.
    // Ej: los que se mueven usan la animación de caminar; los quietos, la de esperar.
    for (const Walker* walker : ordered) {
        // Cuadro que le toca, desfasado para que no se muevan todos igual.
        // Ej: (walkFrame + 3) % 4.
        const int baseFrame = walker->moving ? walkFrame : idleFrame;
        const int frame = (baseFrame + walker->frameOffset) % SpriteBank::PERSON_FRAMES;

        // Busca el sprite del color y cuadro de esta persona.
        // Ej: color 5, cuadro 2 -> personas/rosado/caminar_2.png.
        ALLEGRO_BITMAP* sprite = sprites.getPerson(walker->color, frame);

        // Si no hay sprite (color raro en el nivel), se salta.
        // Ej: color 9 no tiene imagen.
        if (sprite == nullptr) {
            continue;
        }

        // Dibuja el sprite escalado con los pies en (x, y).
        // Ej: al_draw_scaled_bitmap(imagen, origenX, origenY, anchoOrigen, altoOrigen, x, y, ancho, alto, 0).
        al_draw_scaled_bitmap(sprite, 0, 0,
                              al_get_bitmap_width(sprite), al_get_bitmap_height(sprite),
                              walker->x - PERSON_SIZE / 2.0f, walker->y - PERSON_SIZE * 0.9f,
                              PERSON_SIZE, PERSON_SIZE, 0);
    }

    // Dibuja a las personas que van caminando hacia su bus.
    for (const Boarder& boarder : boarders) {
        const float t = std::min(1.0f, boarder.elapsed / boarder.duration);
        const float x = boarder.startX + (boarder.targetX - boarder.startX) * t;
        const float y = boarder.startY + (boarder.targetY - boarder.startY) * t;
        const int frame = (walkFrame + boarder.frameOffset) % SpriteBank::PERSON_FRAMES;
        ALLEGRO_BITMAP* sprite = sprites.getPerson(boarder.color, frame);
        if (sprite == nullptr) {
            continue;
        }
        al_draw_scaled_bitmap(sprite, 0, 0,
                              al_get_bitmap_width(sprite), al_get_bitmap_height(sprite),
                              x - PERSON_SIZE / 2.0f, y - PERSON_SIZE * 0.9f,
                              PERSON_SIZE, PERSON_SIZE, 0);
    }
}