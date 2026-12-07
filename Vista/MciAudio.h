/**
 * @file MciAudio.h
 * @brief Definición de la clase base MciAudio
 *
 * @details
 * Clase base de los sonidos del juego (la música, el motor y los efectos). Tiene
 * lo que todos necesitan para hablar con la API de sonido de Windows (MCI, de la
 * librería winmm): enviar una orden escrita como texto, abrir un archivo .mp3 con
 * un nombre corto y cerrarlo. Así ese código no se repite en cada clase hija
 * (regla DRY). Solo las clases hijas pueden usarla (constructor protegido).
 *
 * Las órdenes NO las ejecuta el ciclo del juego: se dejan en una fila y las hace
 * un hilo aparte (un "trabajador" de sonido). Windows a veces tarda hasta 0.1
 * segundos en responder una orden como "play"; si el juego esperara esa
 * respuesta, se congelaría justo en el choque o cuando arranca un bus. Con el
 * hilo aparte, el juego deja la orden y sigue dibujando enseguida.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   MciAudio (clase base de LoopingSound y SoundEffect)
 *
 * Responsabilidades:
 *  - Enviar órdenes de sonido a Windows sin detener el juego (las hace el hilo de sonido).
 *  - Abrir un archivo de audio con un nombre corto (alias) y cerrarlo.
 *
 * Colaboradores:
 *  - LoopingSound, SoundEffect:
 *      * Heredan de MciAudio y usan sus métodos protegidos.
 *  - API de sonido de Windows (MCI):
 *      * Recibe las órdenes y reproduce los .mp3.
 *
 * -----------------------------------------------------------------------------
 *
 * @author Santiago Caicedo Cabrera, Gabriela Castaño Castillo, Alonso Javier Diaz Veliz, Jesus Rodrigo Arango Arias, Luis Felipe Mosquera Machado
 * @email santiago.caicedo.cabrera@correounivalle.edu.co, gabriela.castano@correounivalle.edu.co, alonso.diaz@correounivalle.edu.co, arango.jesus@correounivalle.edu.co
 */

#pragma once
// Trae std::string para las rutas y las órdenes de sonido.
// Ej: "play busfever_musica repeat".
#include <string>

class MciAudio {
protected:
    // Constructor protegido: solo las clases hijas pueden crear un MciAudio.
    // Ej: LoopingSound(...) : MciAudio() {}
    MciAudio() = default;

    // Deja una orden de sonido en la fila del hilo de sonido y sigue enseguida (no espera a Windows).
    // Ej: send("pause busfever_musica") tarda unos microsegundos aunque Windows tarde más.
    static void send(const std::string& command);

    // Abre un archivo de audio y le pone un nombre corto; retorna false si no se pudo.
    // Esta sí espera la respuesta de Windows (solo se usa al abrir la ventana, no en pleno juego).
    // Ej: openFile("assets/sonido/ost/fondo.mp3", "busfever_musica").
    static bool openFile(const std::string& path, const std::string& alias);

    // Cierra el archivo que tiene ese nombre corto (también deja de sonar).
    // Ej: closeFile("busfever_musica").
    static void closeFile(const std::string& alias);

public:
    // Destructor virtual: destruye bien a las clases hijas.
    // Ej: si se borra un MciAudio* que es un SoundEffect, se llama al destructor de SoundEffect.
    virtual ~MciAudio() = default;
};
