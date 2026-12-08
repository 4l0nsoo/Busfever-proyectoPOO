/**
 * @file SoundEffect.h
 * @brief Declaración de la clase SoundEffect, derivada de MciAudio.
 *
 * @details
 * Administra la reproducción multicanal (round-robin) de efectos de sonido
 * puntuales en formato .mp3 mediante la API multimedia de Windows (MCI).
 * Permite superponer disparos rápidos de audio (como el abordaje de pasajeros
 * o colisiones) sin recortes ni bloqueos en el hilo principal.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   SoundEffect (hereda públicamente de MciAudio)
 *
 * Responsabilidades:
 *   - Precargar múltiples canales independientes para un mismo archivo de audio (initialize()).
 *   - Reproducir el efecto rotando entre los canales disponibles (play()).
 *   - Silenciar o reactivar el efecto y detener canales activos (setMuted() / stopAll()).
 *   - Cortar automáticamente canales activos tras un periodo de inactividad (update()).
 *   - Liberar todos los canales abiertos al destruir la instancia.
 *
 * Colaboradores:
 *   - MciAudio:
 *       * Clase base de la cual hereda el envío asíncrono de comandos MCI y apertura/cierre de archivos.
 *   - SceneryWindow:
 *       * Dispara efectos sonoros ante eventos del juego (abordaje, choque, victoria y derrota).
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
// Clase base con lo común de los sonidos (enviar órdenes a Windows, abrir y cerrar archivos).
// Ej: SoundEffect usa send() y openFile() heredados.
#include "MciAudio.h"
// Trae std::string para la ruta del archivo y los nombres de los canales.
// Ej: "busfever_efecto_3".
#include <string>

class SoundEffect : public MciAudio {
private:
    // Ruta del archivo del efecto, relativa a la carpeta del proyecto.
    // Ej: "assets/sonido/efectos/subir_pasajeros.mp3".
    std::string path;

    // Comienzo del nombre corto de cada canal (se le agrega el número del canal).
    // Ej: "busfever_efecto_" -> "busfever_efecto_0", "busfever_efecto_1"...
    std::string aliasPrefix;

    // Cantidad de canales: cuántas veces puede sonar el efecto al mismo tiempo.
    // Ej: 6 para subir pasajeros (suben muy seguido); 1 para ganar o perder (suena una sola vez).
    int channels;

    // Canal que se usará la próxima vez que suene el efecto.
    // Ej: 0, 1, 2... y después de channels - 1 vuelve a 0.
    int nextChannel;

    // Indica si todos los canales se pudieron abrir.
    // Ej: false si no existe el .mp3 (el juego sigue sin este efecto).
    bool ready;

    // Indica si el jugador silenció el sonido.
    // Ej: true después de presionar el botón del parlante.
    bool muted;

    // Milisegundo del archivo donde empieza el sonido de verdad (se salta el silencio del comienzo).
    // Corrección: subir_pasajeros.mp3 tiene 0.7 segundos de silencio al principio; si se reproducía desde 0,
    // el sonido llegaba tarde (cuando los pasajeros ya habían subido) o no alcanzaba a oírse.
    // Ej: 680 -> cada vez suena desde el milisegundo 680 del archivo.
    int startMs;

    // Segundos sin pedir el efecto después de los cuales se callan todos los canales (0 = nunca se corta).
    // Ej: 0.2 -> si en 0.2 segundos no sube nadie, el sonido de subir se calla aunque el archivo no haya terminado.
    double cutAfter;

    // Segundos que han pasado desde la última vez que sonó el efecto.
    // Ej: 0.05 justo después de que entró un pasajero.
    double silentTime;

    // Indica si hay efectos sonando que todavía se pueden cortar.
    // Ej: true después de play(); false después de cortarlos.
    bool active;

    // Retorna el nombre corto de un canal.
    // Ej: aliasOf(3) -> "busfever_efecto_3".
    std::string aliasOf(int channel) const;

public:
    // Volumen del efecto de 0 (silencio) a 1000 (volumen original del archivo).
    // Ej: 500 -> más bajo que la música para que no moleste al sonar tantas veces.
    static const int VOLUME = 500;

    // Guarda la ruta del efecto, el comienzo del nombre de sus canales, desde dónde suena, cuándo cortarlo
    // y cuántos canales usar.
    // "startMs": milisegundo del archivo donde empieza el sonido (0 = desde el principio).
    // "cutAfter": segundos sin pedir el efecto para callarlo (0 = suena completo siempre).
    // "channels": cuántas veces puede sonar al mismo tiempo (si suena una más, se reinicia el canal más viejo).
    // Ej: SoundEffect boardSound("assets/sonido/efectos/subir_pasajeros.mp3", "busfever_subir_", 680, 0.3, 6);
    SoundEffect(const std::string& path, const std::string& aliasPrefix, int startMs = 0, double cutAfter = 0.0,
                int channels = 6);

    // Cierra todos los canales si estaban abiertos.
    // Ej: se llama solo al terminar SceneryWindow::run().
    ~SoundEffect() override;

    // Se prohíbe copiar: dos objetos cerrarían los mismos canales.
    // Ej: SoundEffect otro = boardSound; da error de compilación.
    SoundEffect(const SoundEffect&) = delete;

    // Se prohíbe asignar por la misma razón.
    // Ej: otro = boardSound; da error de compilación.
    SoundEffect& operator=(const SoundEffect&) = delete;

    // Abre el efecto en todos los canales y los deja listos; retorna false si no se pudo.
    // Ej: if (!boardSound.initialize()) { ...se juega sin este efecto... }
    bool initialize();

    // Hace sonar el efecto desde "startMs" en el siguiente canal (si no está silenciado).
    // Ej: boardSound.play(); cuando una persona entra a su bus.
    void play();

    // Silencia (true) o vuelve a activar (false) el efecto; al silenciar, calla los que estaban sonando.
    // Ej: boardSound.setMuted(true) al presionar el botón del parlante.
    void setMuted(bool muted);

    // Avanza el tiempo: si pasaron "cutAfter" segundos sin pedir el efecto, calla todos los canales.
    // Ej: boardSound.update(1.0 / 60.0); en cada cuadro -> se calla 0.2 s después del último pasajero.
    void update(double seconds);

    // Calla enseguida todos los canales (los archivos quedan abiertos para volver a sonar).
    // Ej: al silenciar o cuando los pasajeros terminaron de subir.
    void stopAll();
};