/**
 * @file Animation.h
 * @brief Declaración de la clase Animation.
 *
 * @details
 * Controla el ciclo temporal de cuadros (frames) de las animaciones visuales
 * del juego Bus Fever Party sin acoplarse al renderizado directo. Acumula el
 * tiempo transcurrido y calcula de forma cíclica el índice del cuadro actual.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   Animation
 *
 * Responsabilidades:
 *   - Almacenar la cantidad total de cuadros (frameCount) y la duración de cada cuadro.
 *   - Acumular el tiempo transcurrido mediante update() y avanzar cíclicamente de cuadro.
 *   - Proveer el índice del cuadro activo (getFrame()) y el total de cuadros (getFrameCount()).
 *
 * Colaboradores:
 *   - PassengerRenderer:
 *       * Utiliza instancias de Animation para animar el desplazamiento de los pasajeros.
 *   - BoardRenderer:
 *       * Utiliza instancias de Animation para animar los vehículos en el tablero.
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

class Animation {
private:
    // Cantidad de cuadros de la animación.
    // Ej: 4 para caminar (pie izquierdo, quieto, pie derecho, quieto).
    int frameCount;

    // Segundos que dura cada cuadro en pantalla.
    // Ej: 0.15 -> se cambia de cuadro unas 6 o 7 veces por segundo.
    double secondsPerFrame;

    // Tiempo acumulado desde que empezó el cuadro actual.
    // Ej: si llega a 0.15, se pasa al siguiente cuadro.
    double elapsed;

    // Número del cuadro actual (empieza en 0).
    // Ej: va 0, 1, 2, 3, 0, 1, 2, 3...
    int currentFrame;

public:
    // Crea la animación con su cantidad de cuadros y la duración de cada uno.
    // Ej: Animation walk(4, 0.15);
    Animation(int frameCount, double secondsPerFrame);

    // Suma el tiempo que pasó y avanza de cuadro cuando toca.
    // Ej: walk.update(1.0 / 60.0); en cada tic del temporizador.
    void update(double seconds);

    // Retorna el número del cuadro que toca mostrar.
    // Ej: 2 -> se dibuja caminar_2.png.
    int getFrame() const;

    // Retorna cuántos cuadros tiene la animación.
    // Ej: 4 para caminar, 2 para los buses.
    int getFrameCount() const;
};
