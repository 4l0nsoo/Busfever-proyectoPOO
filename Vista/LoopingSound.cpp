/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase LoopingSound. Contiene la lógica
    para precargar archivos .mp3 mediante alias MCI, iniciar su reproducción
    en bucle continuo, controlar estados de pausa, detención y silencio, y
    liberar el recurso al destruir el objeto.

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

 #include "LoopingSound.h"

// Constructor: guarda la ruta, el nombre corto y el volumen; el archivo se abre después con initialize().
// Ej: LoopingSound music("assets/sonido/ost/fondo.mp3", "busfever_musica", 600);
LoopingSound::LoopingSound(const std::string& path, const std::string& alias, int volume)
    : path(path), alias(alias), volume(volume), ready(false), playing(false), paused(false), muted(false) {}

LoopingSound::~LoopingSound() {
    // Si el archivo nunca se abrió, no hay nada que cerrar.
    // Ej: el computador no tiene sonido.
    if (!ready) {
        return;
    }

    // Cierra el archivo (también deja de sonar); método heredado de MciAudio.
    // Ej: al cerrar la ventana mientras se juega.
    closeFile(alias);
}

bool LoopingSound::initialize() {
    // Abre el .mp3 con su nombre corto (método heredado de MciAudio).
    // Ej: open "C:\...\motor.mp3" type mpegvideo alias busfever_motor.
    ready = openFile(path, alias);

    // Si no se pudo abrir, no hay nada más que preparar.
    // Ej: no existe el archivo.
    if (!ready) {
        return false;
    }

    // Lo hace sonar una vez en silencio y lo deja en pausa (no detenido) para que Windows lo tenga listo.
    // Ej: volumen 0 -> play -> pause.
    send("setaudio " + alias + " volume to 0");
    send("play " + alias + " from 0");
    send("pause " + alias);

    // Le pone su volumen normal.
    // Ej: setaudio busfever_musica volume to 600.
    send("setaudio " + alias + " volume to " + std::to_string(volume));
    return true;
}

bool LoopingSound::play() {
    // Si el archivo no se pudo abrir, no hay nada que reproducir.
    // Ej: el juego sigue en silencio.
    if (!ready) {
        return false;
    }

    // Vuelve al principio del archivo.
    // Ej: al reiniciar el nivel la música empieza otra vez.
    send("seek " + alias + " to start");

    // Reproduce en bucle: al terminar vuelve a empezar (la orden la hace el hilo de sonido).
    // Ej: play busfever_motor repeat.
    send("play " + alias + " repeat");

    // Queda sonando.
    // Ej: playing = true.
    playing = true;

    // Recién empieza: no está en pausa.
    // Ej: paused = false.
    paused = false;
    return playing;
}

void LoopingSound::setPaused(bool paused) {
    // Si no está sonando o ya está en el estado pedido, no se le avisa nada a Windows.
    // Ej: se llama en cada vuelta del ciclo, pero solo hace algo cuando cambia.
    if (!playing || this->paused == paused) {
        return;
    }

    // Pausa o continúa desde donde iba (no vuelve al principio).
    // Ej: "pause busfever_musica" o "resume busfever_musica".
    send((paused ? "pause " : "resume ") + alias);

    // Recuerda el estado nuevo.
    // Ej: this->paused = true.
    this->paused = paused;
}

void LoopingSound::stop() {
    // Si no está sonando, no hay nada que detener.
    // Ej: stop() en el menú principal.
    if (!playing) {
        return;
    }

    // Detiene el sonido (el archivo queda abierto para la próxima vez).
    // Ej: stop busfever_motor.
    send("stop " + alias);

    // Ya no suena ni está en pausa.
    // Ej: playing = false.
    playing = false;
    paused = false;
}

void LoopingSound::setMuted(bool muted) {
    // Recuerda si está silenciado (aunque el archivo no se haya podido abrir, el botón lo muestra).
    // Ej: this->muted = true.
    this->muted = muted;

    // Si el archivo no se abrió, no hay volumen que cambiar.
    // Ej: el computador no tiene sonido.
    if (!ready) {
        return;
    }

    // Volumen 0 para silenciar o el volumen normal para volver a escucharlo.
    // El volumen se queda así aunque vuelva a empezar (play() no lo cambia).
    // Ej: "setaudio busfever_musica volume to 0".
    send("setaudio " + alias + " volume to " + std::to_string(muted ? 0 : volume));
}

bool LoopingSound::isMuted() const {
    // Retorna si está silenciado.
    // Ej: true después de setMuted(true).
    return muted;
}