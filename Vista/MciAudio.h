/**
 * @file MciAudio.h
 * @brief Declaración de la clase base MciAudio.
 *
 * @details
 * Proporciona la capa base de comunicación con la API multimedia de Windows
 * (MCI / winmm) para reproducir archivos de audio .mp3 sin bloquear el hilo
 * principal de renderizado. Despacha los comandos mediante un hilo trabajador
 * dedicado con cola sincronizada.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   MciAudio (clase base protegida para sonidos del sistema)
 *
 * Responsabilidades:
 *   - Enviar cadenas de comandos MCI de forma asíncrona sin congelar la interfaz (send()).
 *   - Resolver rutas absolutas y abrir archivos multimedia con alias únicos (openFile()).
 *   - Cerrar dispositivos multimedia asociados a un alias al finalizar (closeFile()).
 *
 * Colaboradores:
 *   - LoopingSound y SoundEffect:
 *       * Clases derivadas que reutilizan las operaciones protegidas de control MCI.
 *   - Windows Multimedia API (winmm / mciSendStringA):
 *       * Ejecuta la decodificación y reproducción de audio en segundo plano.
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
