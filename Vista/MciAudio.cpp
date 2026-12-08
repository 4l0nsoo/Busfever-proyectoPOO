/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de la clase base MciAudio y del trabajador de audio en
    segundo plano (AudioWorker). Gestiona una cola sincronizada con mutex y
    variables de condición para ejecutar comandos mciSendStringA en un hilo
    independiente sin afectar la fluidez de los 60 FPS en Allegro.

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

#include "MciAudio.h"
// API de Windows: trae los tipos básicos, GetFullPathNameA (ruta completa de un archivo)
// y los mensajes de Windows que el hilo de sonido atiende.
// Ej: "assets/sonido/ost/fondo.mp3" -> "C:\...\assets\sonido\ost\fondo.mp3".
#include <windows.h>
// API de sonido de Windows (MCI): trae mciSendStringA, que recibe órdenes escritas como texto.
// Ej: mciSendStringA("play busfever_musica repeat", ...).
#include <mmsystem.h>
// Hilo aparte que ejecuta las órdenes de sonido.
// Ej: std::thread hilo(funcion); corre la función al mismo tiempo que el juego.
#include <thread>
// Candado para que el juego y el hilo de sonido no toquen la fila al mismo tiempo.
// Ej: std::lock_guard<std::mutex> candado(mutex);
#include <mutex>
// Aviso entre hilos: el juego "despierta" al hilo de sonido cuando deja una orden.
// Ej: condition.notify_one();
#include <condition_variable>
// Fila de órdenes: la primera que entra es la primera que se ejecuta.
// Ej: std::queue<AudioJob>.
#include <queue>
// Respuesta que el hilo de sonido le devuelve al juego (solo para abrir archivos).
// Ej: std::promise<bool> -> el hilo responde true si el archivo se abrió.
#include <future>
// Trae std::chrono::milliseconds para que el hilo revise los mensajes de Windows cada 10 ms.
// Ej: std::chrono::milliseconds(10).
#include <chrono>

// Espacio de nombres anónimo: el hilo de sonido solo lo usa este archivo.
// Ej: otro .cpp no puede crear otro AudioWorker.
namespace {

// Una orden de sonido que está esperando en la fila.
// Ej: {"play busfever_motor repeat", nullptr}.
struct AudioJob {
    // Orden escrita como texto para Windows.
    // Ej: "pause busfever_subir_3".
    std::string command;

    // Dónde avisar si la orden funcionó (nullptr si nadie espera la respuesta).
    // Ej: al abrir un archivo se espera la respuesta; al pausar, no.
    std::promise<bool>* result;
};

// Trabajador de sonido: un hilo aparte que saca órdenes de la fila y se las pasa a Windows, una por una.
// Ej: el juego deja "play busfever_choque_0 from 70" y sigue dibujando; el hilo la ejecuta enseguida.
class AudioWorker {
private:
    // Candado de la fila: solo un hilo a la vez puede meter o sacar órdenes.
    // Ej: mientras el juego agrega una orden, el hilo de sonido espera.
    std::mutex mutex;

    // Aviso para despertar al hilo de sonido cuando llega una orden nueva.
    // Ej: condition.notify_one() después de agregar una orden.
    std::condition_variable condition;

    // Fila de órdenes pendientes.
    // Ej: ["play busfever_motor repeat", "pause busfever_motor"].
    std::queue<AudioJob> jobs;

    // Indica si el hilo debe seguir trabajando (false al cerrar el juego).
    // Ej: true mientras el juego está abierto.
    bool running;

    // El hilo de sonido (va de último para que la fila y el candado ya existan cuando arranque).
    // Ej: ejecuta loop() desde que se crea el AudioWorker.
    std::thread thread;

    // Atiende los mensajes de Windows de este hilo (el reproductor de .mp3 los necesita para funcionar bien).
    // Ej: avisos internos del reproductor.
    static void pumpMessages() {
        // Mensaje de Windows que se está atendiendo.
        // Ej: un aviso del reproductor.
        MSG message;

        // Atiende todos los mensajes que estén esperando, sin detenerse si no hay ninguno.
        // Ej: PeekMessage retorna 0 cuando ya no quedan.
        while (PeekMessage(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessage(&message);
        }
    }

    // Lo que hace el hilo de sonido todo el tiempo: esperar órdenes y ejecutarlas.
    // Ej: saca "pause busfever_motor" de la fila y se la pasa a Windows.
    void loop() {
        // Repite hasta que se cierre el juego y ya no queden órdenes.
        // Ej: al cerrar la ventana termina de cerrar los archivos y sale.
        while (true) {
            // Orden que se va a ejecutar en esta vuelta.
            // Ej: {"play busfever_choque_0 from 70", nullptr}.
            AudioJob job;

            // Bloque con el candado puesto: solo aquí se toca la fila.
            // Ej: se suelta al salir de las llaves.
            {
                // Pone el candado (se quita solo al terminar el bloque).
                // Ej: std::unique_lock permite que wait_for lo suelte mientras espera.
                std::unique_lock<std::mutex> lock(mutex);

                // Espera hasta 10 ms a que llegue una orden o a que se cierre el juego.
                // Ej: si no llega nada en 10 ms, sigue para atender los mensajes de Windows.
                condition.wait_for(lock, std::chrono::milliseconds(10),
                                   [this]() { return !jobs.empty() || !running; });

                // Si no hay órdenes: si el juego se cerró, termina; si no, atiende mensajes y vuelve a esperar.
                // Ej: running = false y la fila vacía -> sale del ciclo.
                if (jobs.empty()) {
                    if (!running) {
                        break;
                    }
                    lock.unlock();
                    pumpMessages();
                    continue;
                }

                // Saca la primera orden de la fila.
                // Ej: job = "play busfever_motor repeat".
                job = jobs.front();
                jobs.pop();
            }

            // Le pasa la orden a Windows (aquí sí se espera a Windows, pero el juego sigue dibujando).
            // Ej: 0 significa que Windows la aceptó.
            const bool ok = mciSendStringA(job.command.c_str(), nullptr, 0, nullptr) == 0;

            // Si alguien espera la respuesta, se la entrega.
            // Ej: openFile recibe true si el archivo se abrió.
            if (job.result != nullptr) {
                job.result->set_value(ok);
            }

            // Atiende los mensajes de Windows después de cada orden.
            // Ej: avisos del reproductor de .mp3.
            pumpMessages();
        }
    }

    // Agrega una orden a la fila y despierta al hilo de sonido.
    // Ej: push({"pause busfever_motor", nullptr}).
    void push(const AudioJob& job) {
        // Bloque con el candado puesto para agregar la orden.
        // Ej: el hilo de sonido no puede sacar órdenes mientras tanto.
        {
            std::lock_guard<std::mutex> lock(mutex);
            jobs.push(job);
        }

        // Despierta al hilo de sonido para que la ejecute ya.
        // Ej: deja de esperar los 10 ms.
        condition.notify_one();
    }

public:
    // Crea el trabajador y arranca su hilo.
    // Ej: se crea solo la primera vez que algún sonido envía una orden.
    AudioWorker() : running(true), thread(&AudioWorker::loop, this) {}

    // Al cerrar el juego: le avisa al hilo que termine, espera a que cierre los archivos que faltan y sale.
    // Ej: se llama solo cuando termina el programa.
    ~AudioWorker() {
        // Bloque con el candado puesto para cambiar running.
        // Ej: running = false.
        {
            std::lock_guard<std::mutex> lock(mutex);
            running = false;
        }

        // Despierta al hilo para que vea que debe terminar.
        // Ej: si estaba esperando, deja de esperar.
        condition.notify_one();

        // Espera a que el hilo termine las órdenes que quedaban (por ejemplo, cerrar los archivos).
        // Ej: join() regresa cuando loop() sale del ciclo.
        thread.join();
    }

    // Deja una orden en la fila y sigue enseguida (no espera la respuesta).
    // Ej: post("play busfever_choque_0 from 70").
    void post(const std::string& command) {
        push({command, nullptr});
    }

    // Deja una orden en la fila y espera la respuesta de Windows.
    // Ej: postAndWait("open ... alias busfever_musica") -> true si se abrió.
    bool postAndWait(const std::string& command) {
        // Lugar donde el hilo de sonido dejará la respuesta.
        // Ej: promise -> future.
        std::promise<bool> result;
        std::future<bool> answer = result.get_future();

        // Deja la orden con el lugar de la respuesta.
        // Ej: {"open ...", &result}.
        push({command, &result});

        // Espera la respuesta (solo se usa al abrir archivos, al abrir la ventana).
        // Ej: true si Windows abrió el archivo.
        return answer.get();
    }
};

// Retorna el único trabajador de sonido del programa (se crea la primera vez que se pide).
// Ej: worker().post("pause busfever_motor").
AudioWorker& worker() {
    // Variable static dentro de la función: se crea una sola vez y vive hasta que termina el programa.
    // Ej: todos los sonidos comparten el mismo hilo.
    static AudioWorker instance;
    return instance;
}

}

void MciAudio::send(const std::string& command) {
    // Deja la orden en la fila del hilo de sonido y sigue enseguida.
    // Ej: "pause busfever_musica".
    worker().post(command);
}

bool MciAudio::openFile(const std::string& path, const std::string& alias) {
    // Espacio para la ruta completa del archivo.
    // Ej: hasta MAX_PATH (260) letras.
    char fullPath[MAX_PATH];

    // Convierte la ruta relativa en ruta completa (Windows la necesita así).
    // Ej: "assets/sonido/ost/fondo.mp3" -> "C:\...\PROYECTO 1 POO - MENU - NIVELES\assets\sonido\ost\fondo.mp3".
    if (GetFullPathNameA(path.c_str(), MAX_PATH, fullPath, nullptr) == 0) {
        return false;
    }

    // Abre el archivo como audio (mpegvideo es el tipo que lee .mp3) y le pone el nombre corto.
    // La ruta va entre comillas porque tiene espacios. Aquí sí se espera la respuesta.
    // Ej: open "C:\...\fondo.mp3" type mpegvideo alias busfever_musica.
    return worker().postAndWait("open \"" + std::string(fullPath) + "\" type mpegvideo alias " + alias);
}

void MciAudio::closeFile(const std::string& alias) {
    // Cierra el archivo (si estaba sonando, deja de sonar).
    // Ej: close busfever_musica.
    send("close " + alias);
}
