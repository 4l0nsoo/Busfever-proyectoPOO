/**
 * @file Scenery.h
 * @brief Declaración de la clase Scenery.
 *
 * @details
 * Administra la carga, renderizado y liberación de memoria de la imagen de
 * fondo principal del juego (assets/escenario.png) en Allegro 5, representando
 * la capa base sobre la cual se dibujan los pasajeros, vehículos y botones.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   Scenery (implementa IRenderable)
 *
 * Responsabilidades:
 *   - Cargar desde disco el bitmap del escenario principal (loadBackground()).
 *   - Dibujar la imagen de fondo en el origen lógico de la ventana (draw()).
 *   - Liberar de forma segura el bitmap de Allegro al destruirse la instancia.
 *
 * Colaboradores:
 *   - IRenderable:
 *       * Interfaz gráfica que implementa mediante update() y draw().
 *   - AllegroWindow y SceneryWindow:
 *       * Proveen el contexto gráfico activo y coordinan el dibujado de la escena.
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

// Trae los tipos de Allegro, como ALLEGRO_BITMAP (una imagen en memoria).
// Ej: el fondo escenario.png se guarda en un ALLEGRO_BITMAP*.
#include <allegro5/allegro.h>

// Trae std::string para recibir la ruta del archivo.
// Ej: "assets/escenario.png".
#include <string>

// Interfaz de todo lo que se dibuja (el fondo es uno más de la lista).
// Ej: SceneryWindow dibuja el fondo, las personas y los buses con el mismo ciclo.
#include "IRenderable.h"

class Scenery : public IRenderable {
private:
    // Imagen de fondo (nullptr mientras no se cargue).
    // Ej: al_load_bitmap("assets/escenario.png") devuelve este puntero.
    ALLEGRO_BITMAP* background;

public:
    // Constructor: todavía no carga nada, deja el puntero en nullptr.
    // Ej: Scenery scenery; no abre ningún archivo aún.
    Scenery();

    // Destructor: libera la imagen de fondo.
    // Ej: se llama solo al terminar el main.
    ~Scenery();

    // Se prohíbe copiar: dos objetos liberarían la misma imagen.
    // Ej: Scenery otra = scenery; da error de compilación.
    Scenery(const Scenery&) = delete;

    // Se prohíbe asignar un fondo a otro por la misma razón.
    // Ej: otra = scenery; también da error de compilación.
    Scenery& operator=(const Scenery&) = delete;

    // Carga la imagen de fondo; retorna false si no la encuentra.
    // Ej: scenery.loadBackground("assets/escenario.png");
    // Debe llamarse DESPUÉS de crear la ventana (AllegroWindow::initialize).
    bool loadBackground(const std::string& backgroundPath);

    // El fondo no tiene animación, así que no hace nada.
    // Ej: scenery.update(0.016); no cambia la imagen.
    void update(double seconds) override;

    // Dibuja la imagen de fondo ocupando toda la ventana.
    // Ej: scenery.draw(); y luego window.present(); para verla.
    void draw() const override;
};
