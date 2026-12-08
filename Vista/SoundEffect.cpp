/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase SoundEffect. Contiene la lógica
    de precarga silenciosa de canales MCI, rotación circular de reproducción,
    corte por tiempo de inactividad y pausa rápida de todos los canales.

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
#include "SoundEffect.h"

// Constructor: guarda la ruta, el comienzo del nombre de los canales, desde dónde suena, cuándo cortar y cuántos canales usar;
// los canales se abren después con initialize().
// Ej: SoundEffect boardSound("assets/sonido/efectos/subir_pasajeros.mp3", "busfever_subir_", 680, 0.3, 6);
SoundEffect::SoundEffect(const std::string& path, const std::string& aliasPrefix, int startMs, double cutAfter,
                         int channels)
    : path(path), aliasPrefix(aliasPrefix), channels(channels < 1 ? 1 : channels), nextChannel(0),
      ready(false), muted(false),
      startMs(startMs), cutAfter(cutAfter), silentTime(0.0), active(false) {}

SoundEffect::~SoundEffect() {
    // Si los canales nunca se abrieron, no hay nada que cerrar.
    // Ej: no existe el .mp3.
    if (!ready) {
        return;
    }

    // Cierra cada canal (método heredado de MciAudio).
    // Ej: close busfever_subir_0 ... close busfever_subir_5.
    for (int channel = 0; channel < channels; channel++) {
        closeFile(aliasOf(channel));
    }
}

std::string SoundEffect::aliasOf(int channel) const {
    // Junta el comienzo del nombre con el número del canal.
    // Ej: "busfever_subir_" + "3" = "busfever_subir_3".
    return aliasPrefix + std::to_string(channel);
}

bool SoundEffect::initialize() {
    // Abre el mismo archivo una vez por canal.
    // Ej: 6 canales -> 6 veces subir_pasajeros.mp3 con nombres distintos.
    for (int channel = 0; channel < channels; channel++) {
        // Si un canal no se pudo abrir, se cierran los que ya estaban abiertos y se avisa con false.
        // Ej: el archivo no existe -> falla el canal 0.
        if (!openFile(path, aliasOf(channel))) {
            for (int opened = 0; opened < channel; opened++) {
                closeFile(aliasOf(opened));
            }
            return false;
        }

        // Lo hace sonar una vez en silencio y lo deja en pausa (no detenido) para que Windows lo tenga listo
        // (si se detiene, la siguiente vez Windows tarda más en arrancarlo).
        // Ej: volumen 0 -> play -> pause.
        send("setaudio " + aliasOf(channel) + " volume to 0");
        send("play " + aliasOf(channel) + " from 0");
        send("pause " + aliasOf(channel));

        // Le pone el volumen normal del efecto.
        // Ej: setaudio busfever_subir_0 volume to 500.
        send("setaudio " + aliasOf(channel) + " volume to " + std::to_string(VOLUME));
    }

    // Todos los canales quedaron listos.
    // Ej: ya se puede llamar a play().
    ready = true;
    return true;
}

void SoundEffect::play() {
    // Si no se pudo abrir o está silenciado, no suena.
    // Ej: el jugador presionó el botón del parlante.
    if (!ready || muted) {
        return;
    }

    // Suena desde donde empieza el sonido en el canal que toca (si ese canal seguía sonando, vuelve a empezar).
    // Ej: play busfever_subir_2 from 680 (se salta el silencio del comienzo del archivo).
    send("play " + aliasOf(nextChannel) + " from " + std::to_string(startMs));

    // La próxima vez se usa el siguiente canal (después del último vuelve al primero).
    // Ej: 5 -> 0.
    nextChannel = (nextChannel + 1) % channels;

    // Acaba de sonar: el tiempo sin sonar vuelve a 0 y hay efectos que se pueden cortar.
    // Ej: silentTime = 0 y active = true.
    silentTime = 0.0;
    active = true;
}

void SoundEffect::setMuted(bool muted) {
    // Recuerda si está silenciado.
    // Ej: this->muted = true.
    this->muted = muted;

    // Al silenciar, calla también los efectos que estaban sonando.
    // Ej: stop busfever_subir_0 ... stop busfever_subir_5.
    if (muted) {
        stopAll();
    }
}

void SoundEffect::update(double seconds) {
    // Si no hay nada sonando o este efecto nunca se corta, no hay nada que revisar.
    // Ej: cutAfter = 0 -> el efecto siempre suena completo.
    if (!active || cutAfter <= 0.0) {
        return;
    }

    // Suma el tiempo que pasó sin pedir el efecto.
    // Ej: 0.15 + 0.016 = 0.166 segundos.
    silentTime += seconds;

    // Si ya pasó el tiempo límite, se callan todos los canales.
    // Ej: 0.2 segundos sin que suba nadie -> silencio.
    if (silentTime >= cutAfter) {
        stopAll();
    }
}

void SoundEffect::stopAll() {
    // Ya no queda nada sonando que cortar.
    // Ej: active = false.
    active = false;

    // Si los canales no se abrieron, no hay nada que callar.
    // Ej: no existe el .mp3.
    if (!ready) {
        return;
    }

    // Calla cada canal con "pause" (no con "stop"): después de un "stop", Windows suelta el archivo
    // y la siguiente vez que suena tarda unos 80 ms en arrancar (sonaría tarde);
    // después de un "pause" vuelve a sonar enseguida (play ... from startMs empieza donde debe).
    // Ej: pause busfever_subir_0 ... pause busfever_subir_5.
    for (int channel = 0; channel < channels; channel++) {
        send("pause " + aliasOf(channel));
    }
}