/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase MuteButton. Contiene la lógica
    de detección de colisión con el puntero del mouse, el efecto visual de
    presión y el renderizado con primitivas de Allegro 5 del botón y el ícono
    de altavoz con ondas o marca de silencio.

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

#include "MuteButton.h"
#include "SceneLayout.h"

// Trae ALLEGRO_COLOR, al_map_rgb y ALLEGRO_PI.
// Ej: el azul del botón.
#include <allegro5/allegro.h>

// Módulo de figuras: rectángulos redondeados, triángulos, arcos y líneas.
// Ej: al_draw_arc para las ondas de sonido.
#include <allegro5/allegro_primitives.h>

// Espacio de nombres anónimo: medidas que solo usa este archivo.
// Ej: otro .cpp no puede cambiar BUTTON_SIZE.
namespace {

// Lado del botón cuadrado y redondeo de sus esquinas (igual que el botón de pausa).
// Ej: 56 x 56 px con esquinas de 14 px.
const float BUTTON_SIZE = 56.0f;
const float BUTTON_RADIUS = 14.0f;

// Altura del "costado" oscuro que da relieve.
// Ej: 5 px de color oscuro debajo del botón.
const float BUTTON_DEPTH = 5.0f;

// Distancia del centro del botón al borde derecho de la ventana y altura de su centro.
// Ej: centro en (576 - 46, 116) = (530, 116): 70 px debajo del centro del botón de pausa (46).
const float MARGIN = 46.0f;
const float CENTER_Y = 116.0f;

}

// Constructor: ubica el botón debajo del botón de pausa; la música empieza sonando.
// Ej: centro en (530, 116).
MuteButton::MuteButton()
    : centerX(SceneLayout::WIDTH - MARGIN), centerY(CENTER_Y), hovered(false), muted(false) {}

void MuteButton::setMousePosition(float x, float y) {
    // Se ilumina si el mouse está encima.
    // Ej: (530, 116) -> hovered = true.
    hovered = contains(x, y);
}

bool MuteButton::contains(float x, float y) const {
    // Mitad del lado del botón.
    // Ej: 56 / 2 = 28.
    const float half = BUTTON_SIZE / 2.0f;

    // El punto está dentro si cae en el cuadrado del botón (contando el relieve).
    // Ej: x entre 502 y 558, y entre 88 y 144 + el relieve.
    return x >= centerX - half && x <= centerX + half &&
           y >= centerY - half && y <= centerY + half + BUTTON_DEPTH;
}

void MuteButton::setMuted(bool muted) {
    // Guarda el estado para dibujar el icono que corresponde.
    // Ej: true -> parlante con X.
    this->muted = muted;
}

void MuteButton::update(double seconds) {
    // El botón es quieto: no hay nada que actualizar.
    // Ej: (void)seconds evita el aviso de "parámetro sin usar".
    (void)seconds;
}

void MuteButton::draw() const {
    // Mitad del lado del botón, para calcular sus esquinas desde el centro.
    // Ej: 28 px.
    const float half = BUTTON_SIZE / 2.0f;

    // Si el mouse está encima, la cara baja 2 px (como si se presionara).
    // Ej: 0 si no está encima.
    const float press = hovered ? 2.0f : 0.0f;

    // Color de la cara: azul con música, gris silenciado (más claro si el mouse está encima).
    // Ej: silenciado y sin mouse -> gris (122, 130, 154).
    ALLEGRO_COLOR face;
    if (muted) {
        face = hovered ? al_map_rgb(150, 158, 182) : al_map_rgb(122, 130, 154);
    } else {
        face = hovered ? al_map_rgb(92, 165, 250) : al_map_rgb(61, 142, 240);
    }

    // Color del costado (relieve): azul oscuro o gris oscuro.
    // Ej: silenciado -> (84, 90, 112).
    const ALLEGRO_COLOR side = muted ? al_map_rgb(84, 90, 112) : al_map_rgb(31, 92, 184);

    // Costado oscuro del botón (relieve), un poco más abajo.
    // Ej: se ve como el borde de una tecla.
    al_draw_filled_rounded_rectangle(centerX - half, centerY - half + BUTTON_DEPTH,
                                     centerX + half, centerY + half + BUTTON_DEPTH,
                                     BUTTON_RADIUS, BUTTON_RADIUS, side);

    // Cara del botón.
    // Ej: (x1, y1) arriba a la izquierda y (x2, y2) abajo a la derecha.
    al_draw_filled_rounded_rectangle(centerX - half, centerY - half + press,
                                     centerX + half, centerY + half + press,
                                     BUTTON_RADIUS, BUTTON_RADIUS, face);

    // Color blanco del parlante.
    // Ej: blanco sobre azul se distingue fácil.
    const ALLEGRO_COLOR white = al_map_rgb(255, 255, 255);

    // Centro del dibujo del parlante (un poco a la izquierda para dejar espacio a las ondas o a la X).
    // Ej: x = 530 - 6 = 524.
    const float x = centerX - 6.0f;
    const float y = centerY + press;

    // Cuerpo del parlante: rectángulo pequeño a la izquierda.
    // Ej: de (x - 11, y - 5) a (x - 4, y + 5).
    al_draw_filled_rectangle(x - 11.0f, y - 5.0f, x - 4.0f, y + 5.0f, white);

    // Cono del parlante, mitad de arriba: triángulo que se abre hacia la derecha.
    // Ej: esquinas (x - 4, y - 5), (x + 4, y - 12) y (x + 4, y).
    al_draw_filled_triangle(x - 4.0f, y - 5.0f, x + 4.0f, y - 12.0f, x + 4.0f, y, white);

    // Cono del parlante, mitad de abajo.
    // Ej: esquinas (x - 4, y + 5), (x + 4, y + 12) y (x + 4, y).
    al_draw_filled_triangle(x - 4.0f, y + 5.0f, x + 4.0f, y + 12.0f, x + 4.0f, y, white);

    // Cono del parlante, parte del medio (une las dos mitades).
    // Ej: rectángulo de (x - 4, y - 5) a (x + 4, y + 5).
    al_draw_filled_rectangle(x - 4.0f, y - 5.0f, x + 4.0f, y + 5.0f, white);

    // Silenciado: una X a la derecha del parlante.
    // Ej: dos líneas cruzadas de 3 px.
    if (muted) {
        al_draw_line(x + 9.0f, y - 6.0f, x + 19.0f, y + 6.0f, white, 3.0f);
        al_draw_line(x + 9.0f, y + 6.0f, x + 19.0f, y - 6.0f, white, 3.0f);
        return;
    }

    // Con música: dos ondas de sonido (arcos) a la derecha del parlante.
    // Ej: al_draw_arc(cx, cy, radio, ángulo de inicio, ángulo que recorre, color, grosor).
    al_draw_arc(x + 4.0f, y, 7.0f, -ALLEGRO_PI / 4.0f, ALLEGRO_PI / 2.0f, white, 2.5f);
    al_draw_arc(x + 4.0f, y, 13.0f, -ALLEGRO_PI / 4.0f, ALLEGRO_PI / 2.0f, white, 2.5f);
}