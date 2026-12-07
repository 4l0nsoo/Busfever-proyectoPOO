/**
 * @file LoopingSound.h
 * @brief Definición de la clase LoopingSound
 *
 * @details
 * Sonido que se repite en bucle mientras se necesite: se usa para la música de
 * fondo de los niveles y para el motor de los vehículos. Empieza desde el
 * principio con play(), se repite solo al terminar, se puede pausar, detener y
 * silenciar. Antes se llamaba BackgroundMusic y servía solo para la música; ahora
 * recibe su nombre corto y su volumen, así la misma clase sirve para varios
 * sonidos (reutilización de código). Es parte de la Vista (solo presentación):
 * no cambia ninguna regla del juego. Si el archivo no existe o el computador no
 * tiene sonido, el juego sigue funcionando en silencio.
 *
 * Usa la API de sonido de Windows (MCI, de la librería winmm), que ya sabe leer
 * archivos .mp3. No se usa el lector de audio de Allegro (allegro_acodec) porque
 * esa DLL está compilada con otro MinGW y no es compatible con el compilador del
 * proyecto.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   LoopingSound (hereda de MciAudio)
 *
 * Responsabilidades:
 *  - Abrir el archivo de audio y dejarlo listo para sonar sin demoras.
 *  - Reproducirlo en bucle desde el principio.
 *  - Pausar, continuar y detener el sonido.
 *  - Silenciar y volver a activar el sonido.
 *  - Cerrar el archivo al terminar.
 *
 * Colaboradores:
 *  - MciAudio:
 *      * Clase base de la que hereda cómo enviar órdenes a Windows y abrir o cerrar el .mp3.
 *  - SceneryWindow:
 *      * Usa uno para la música (al empezar un nivel) y otro para el motor (mientras un vehículo se mueve).
 *
 * -----------------------------------------------------------------------------
 *
 * @author Santiago Caicedo Cabrera, Gabriela Castaño Castillo, Alonso Javier Diaz Veliz, Jesus Rodrigo Arango Arias, Luis Felipe Mosquera Machado
 * @email santiago.caicedo.cabrera@correounivalle.edu.co, gabriela.castano@correounivalle.edu.co, alonso.diaz@correounivalle.edu.co, arango.jesus@correounivalle.edu.co
 */

#pragma once
// Clase base con lo común de los sonidos (enviar órdenes a Windows, abrir y cerrar archivos).
// Ej: LoopingSound usa send() y openFile() heredados.
#include "MciAudio.h"
// Trae std::string para la ruta del archivo y las órdenes de sonido.
// Ej: "assets/sonido/ost/fondo.mp3".
#include <string>

class LoopingSound : public MciAudio {
private:
    // Ruta del archivo de audio, relativa a la carpeta del proyecto.
    // Ej: "assets/sonido/efectos/motor.mp3".
    std::string path;

    // Nombre corto con el que Windows identifica este sonido (debe ser distinto para cada sonido).
    // Ej: "busfever_musica" o "busfever_motor".
    std::string alias;

    // Volumen normal de 0 (silencio) a 1000 (volumen original del archivo).
    // Ej: 600 para la música, 450 para el motor.
    int volume;

    // Indica si el archivo se pudo abrir.
    // Ej: false si no existe el .mp3 o el computador no tiene sonido (el juego sigue en silencio).
    bool ready;

    // Indica si el sonido está sonando (o pausado) en este momento.
    // Ej: true después de play(); false después de stop().
    bool playing;

    // Indica si el sonido está en pausa.
    // Ej: true mientras está abierto el menú de pausa.
    bool paused;

    // Indica si el jugador silenció el sonido (sigue avanzando por dentro, pero con volumen 0).
    // Ej: true después de presionar el botón del parlante.
    bool muted;

public:
    // Guarda la ruta, el nombre corto y el volumen; todavía no suena nada.
    // Ej: LoopingSound engine("assets/sonido/efectos/motor.mp3", "busfever_motor", 450);
    LoopingSound(const std::string& path, const std::string& alias, int volume);

    // Detiene el sonido y cierra el archivo si estaba abierto.
    // Ej: se llama solo al terminar SceneryWindow::run().
    ~LoopingSound() override;

    // Se prohíbe copiar: dos objetos cerrarían el mismo archivo.
    // Ej: LoopingSound otro = music; da error de compilación.
    LoopingSound(const LoopingSound&) = delete;

    // Se prohíbe asignar por la misma razón.
    // Ej: otro = music; da error de compilación.
    LoopingSound& operator=(const LoopingSound&) = delete;

    // Abre el archivo y lo deja listo (suena una vez en silencio y queda en pausa); retorna false si no se pudo abrir.
    // Ej: if (!music.initialize()) { ...se juega sin música... }
    bool initialize();

    // Empieza el sonido desde el principio y lo repite en bucle; retorna false si el archivo no se abrió.
    // (Windows tarda unos 80 ms en empezar desde cero, aunque el juego no se congela porque la orden la
    // hace el hilo de sonido; para sonidos que se encienden y apagan seguido, como el motor, conviene
    // llamarlo una vez y después solo usar setPaused, que responde enseguida).
    // Ej: music.play() al empezar un nivel; engine.play() una sola vez al abrir la ventana.
    bool play();

    // Pausa (true) o continúa (false) el sonido sin volver al principio.
    // Solo le avisa a Windows cuando cambia, así se puede llamar en cada vuelta del ciclo.
    // Ej: music.setPaused(true) al abrir el menú de pausa.
    void setPaused(bool paused);

    // Detiene el sonido (el archivo queda abierto para volver a sonar con play()).
    // Ej: engine.stop() cuando ya ningún vehículo se mueve.
    void stop();

    // Silencia (true) o vuelve a activar (false) el sonido; sigue avanzando por dentro.
    // Ej: music.setMuted(true) al presionar el botón del parlante.
    void setMuted(bool muted);

    // Retorna true si el sonido está silenciado.
    // Ej: para saber qué icono dibujar en el botón.
    bool isMuted() const;
};
