/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase ParkingRenderer. Contiene la
    lógica de asignación de puestos libres, sincronización con el modelo Parking,
    interpolación suave de llegada desde el tablero y desvanecimiento visual al
    despachar vehículos completos.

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

#include "ParkingRenderer.h"
#include "SceneLayout.h"

// Trae std::min para escoger la escala más pequeña.
// Ej: std::min(0.5f, 1.0f) da 0.5.
#include <algorithm>
#include <cmath>
// Espacio de nombres anónimo: constantes que solo usa este archivo.
// Ej: otro .cpp no puede cambiar SPRITE_CELL.
namespace {

// Tamaño en píxeles de una celda dentro de los sprites de vehículos.
// Ej: un carro mide 64 x 64 y un bus grande 192 x 64 (3 celdas).
const float SPRITE_CELL = 64.0f;

// Largo y ancho máximos de un bus dentro de su puesto (el puesto mide 80 x 100).
// Ej: un bus grande se dibuja de 96 px de largo.
const float SLOT_MAX_LENGTH = 96.0f;
const float SLOT_MAX_WIDTH = 64.0f;

// Segundos de cada cuadro de la animación de los buses.
// Ej: 0.4.
const double VEHICLE_SECONDS_PER_FRAME = 0.4;

// Segundos que tarda un bus en viajar del tablero a su puesto.
// Ej: 0.6 -> el viaje se ve rápido pero se alcanza a notar.
const double ARRIVAL_SECONDS = 0.6;

// Segundos que un bus ya despachado sigue en su puesto mientras la gente sube.
const double LEAVE_SECONDS = 2.0;

// Segundos finales en los que el bus se va apagando antes de desaparecer.
const double FADE_SECONDS = 0.3;

// Mezcla dos valores: t = 0 da a, t = 1 da b.
// Ej: lerp(10, 20, 0.5) = 15.
float lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

}

// Constructor: guarda las referencias y crea la animación de 2 cuadros.
// Ej: ParkingRenderer(parking, sprites).
ParkingRenderer::ParkingRenderer(const Parking& parking, const SpriteBank& sprites)
    : parking(parking), sprites(sprites),
      vehicleAnimation(SpriteBank::VEHICLE_FRAMES, VEHICLE_SECONDS_PER_FRAME) {}

int ParkingRenderer::freeSlot() const {
    // Busca el primer puesto que nadie usa.
    for (int s = 0; s < SceneLayout::PARKING_SLOTS; s++) {
        bool used = false;
        for (const ShownBus& bus : shown) {
            if (bus.slot == s) {
                used = true;
            }
        }
        if (!used) {
            return s;
        }
    }
    return SceneLayout::PARKING_SLOTS - 1;
}

void ParkingRenderer::syncWithModel() {
    const std::vector<Vehicle*>& buses = parking.getBuses();

    // Los dibujados que el modelo ya no tiene se van a ir.
    for (ShownBus& bus : shown) {
        bool inModel = false;
        for (const Vehicle* v : buses) {
            if (v->getId() == bus.id) {
                inModel = true;
            }
        }
        if (!inModel && !bus.leaving) {
            bus.leaving = true;
            bus.leaveTime = 0.0;
        }
    }

    // Los del modelo que no estaban dibujados se agregan en un puesto libre.
    for (const Vehicle* v : buses) {
        bool drawn = false;
        for (const ShownBus& bus : shown) {
            if (bus.id == v->getId()) {
                drawn = true;
            }
        }
        if (!drawn) {
            shown.push_back({v->getId(), v->getColor(), v->getLength(), freeSlot(),
                             false, 0.0f, 0.0f, 0.0f, 1.0f, 0.0, false, 0.0});
        }
    }
}

void ParkingRenderer::update(double seconds) {
    // Avanza la animación de los buses estacionados.
    // Ej: cada 0.4 segundos cambia de cuadro.
    vehicleAnimation.update(seconds);

    syncWithModel();

    // Avanza el viaje de cada bus y el tiempo de los que se van.
    for (ShownBus& bus : shown) {
        bus.elapsed += seconds;
        if (bus.leaving) {
            bus.leaveTime += seconds;
        }
    }
    shown.erase(std::remove_if(shown.begin(), shown.end(),
                               [](const ShownBus& b) { return b.leaving && b.leaveTime >= LEAVE_SECONDS; }),
                shown.end());
}

// Empieza el viaje de un bus que acaba de salir del tablero.
// Ej: startArrival(7, x, y, angulo, escala).
void ParkingRenderer::startArrival(int id, int color, int length, float x, float y, float angle, float scale) {
    shown.push_back({id, color, length, freeSlot(), true, x, y, angle, scale, 0.0, false, 0.0});
}

void ParkingRenderer::reset() {
    shown.clear();
}

bool ParkingRenderer::slotOfColor(int color, int& slot) const {
    // Primero un bus que todavía esté en el modelo.
    for (const ShownBus& bus : shown) {
        if (bus.color == color && !bus.leaving) {
            slot = bus.slot;
            return true;
        }
    }
    // Si no, el último que se despachó de ese color.
    bool found = false;
    for (const ShownBus& bus : shown) {
        if (bus.color == color) {
            slot = bus.slot;
            found = true;
        }
    }
    return found;
}

void ParkingRenderer::draw() const {
    // Recorre los buses dibujados (los del modelo y los que van saliendo).
    for (const ShownBus& bus : shown) {
        // Sprite del color, tamaño y cuadro de animación del bus.
        // Ej: busgrande_1.png rojo.
        const int frame = (vehicleAnimation.getFrame() + bus.id) % SpriteBank::VEHICLE_FRAMES;
        ALLEGRO_BITMAP* sprite = sprites.getVehicle(bus.color, bus.length, frame);
        if (sprite == nullptr) {
            continue;
        }

        // Centro del puesto.
        // Ej: puesto 1 -> (83 + 40, 360 + 50) = (123, 410).
        const float centerX = SceneLayout::SLOT_X[bus.slot] + SceneLayout::SLOT_WIDTH / 2.0f;
        const float centerY = SceneLayout::SLOT_Y + SceneLayout::SLOT_HEIGHT / 2.0f;

        // Escala para que el bus quepa en el puesto (a lo largo y a lo ancho).
        // Ej: bus grande (3 celdas) -> min(96 / 192, 64 / 64) = 0.5.
        const float scale = std::min(SLOT_MAX_LENGTH / (SPRITE_CELL * bus.length),
                                     SLOT_MAX_WIDTH / SPRITE_CELL);

        // Dibuja el bus centrado en el puesto, mirando hacia arriba (-90 grados).
        float drawX = centerX;
        float drawY = centerY;
        float drawScale = scale;
        float drawAngle = -ALLEGRO_PI / 2.0f;

        // Si el bus todavía está viajando, se dibuja entre el tablero y su puesto.
        if (bus.traveling && bus.elapsed < ARRIVAL_SECONDS) {
            const float t = static_cast<float>(bus.elapsed / ARRIVAL_SECONDS);
            const float smooth = t * t * (3.0f - 2.0f * t);

            float turn = drawAngle - bus.startAngle;
            while (turn > ALLEGRO_PI) turn -= 2.0f * ALLEGRO_PI;
            while (turn < -ALLEGRO_PI) turn += 2.0f * ALLEGRO_PI;

            drawX = lerp(bus.startX, centerX, smooth);
            drawY = lerp(bus.startY, centerY, smooth);
            drawScale = lerp(bus.startScale, scale, smooth);
            drawAngle = bus.startAngle + turn * smooth;
        }

        // El bus que ya se despachó se va apagando al final.
        float alpha = 1.0f;
        const double left = LEAVE_SECONDS - bus.leaveTime;
        if (bus.leaving && left < FADE_SECONDS) {
            alpha = static_cast<float>(left / FADE_SECONDS);
        }

        al_draw_tinted_scaled_rotated_bitmap(sprite, al_map_rgba_f(alpha, alpha, alpha, alpha),
                                             al_get_bitmap_width(sprite) / 2.0f,
                                             al_get_bitmap_height(sprite) / 2.0f, drawX, drawY,
                                             drawScale, drawScale, drawAngle, 0);
    }
}