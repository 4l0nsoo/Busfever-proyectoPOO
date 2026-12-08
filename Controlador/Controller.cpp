/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase Controller. Contiene la lógica
    para medir el tiempo de juego, cargar niveles por ruta o dificultad,
    procesar los comandos de selección de vehículos, coordinar el embarque de
    pasajeros y determinar las condiciones de victoria o derrota.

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
#include "Controller.h"
#include <string>
#include <stdexcept>
#include <chrono>

static double currentGameTime() {
    using Clock = std::chrono::steady_clock;

    return std::chrono::duration<double>(
        Clock::now().time_since_epoch()
    ).count();
}

void Controller::loadLevel(const std::string& path) {
    // Le pide al cargador que lea el archivo y llene el tablero y la fila estática.
    // Ej: con "nivel1_facil.txt" quedan 34 buses en traffic y 42 grupos en queue.
    // La lectura del archivo ahora vive en TextLevelLoader (responsabilidad única).
    levelLoader.load(path, traffic, queue);

    // Vacía la fila rotatoria del nivel anterior.
    // Ej: al cambiar del nivel 1 al 2 no quedan pasajeros viejos en la glorieta.
    waitingRoom.clear();

    // Llena la fila rotatoria con los primeros pasajeros de la fila estática.
    // Ej: si caben 120 personas, pasan los primeros grupos hasta completar 120.
    waitingRoom.fillFromQueue();

    // Corrección: vacía el parqueadero del nivel anterior.
    // Ej: sin esto, al cargar otro nivel seguían los buses del nivel anterior y se llenaba enseguida.
    parking.clear();

    parking.getScoreManager().reset();
}

void Controller::loadLevel(Difficulty difficulty) {
    // Carga el archivo que corresponde a la dificultad.
    // Ej: Difficulty::Normal -> loadLevel("nivel2_normal.txt").
    loadLevel(LevelCatalog::getFilePath(difficulty));

    // Recuerda la dificultad cargada (solo si la carga no lanzó excepción).
    // Ej: luego la ventana puede mostrar que se está en el nivel Normal.
    currentDifficulty = difficulty;
}

Difficulty Controller::getCurrentDifficulty() const {
    // Retorna la dificultad del último nivel cargado.
    // Ej: Difficulty::Easy al empezar el juego.
    return currentDifficulty;
}


bool Controller::processCommand(const std::string& command) {
    int id;
    std::size_t parsedCharacters = 0;

    // Convertir el comando a un ID.
    try {
        id = std::stoi(command, &parsedCharacters);
    }
    catch (const std::invalid_argument&) {
        return false;
    }
    catch (const std::out_of_range&) {
        return false;
    }

    // Rechazar texto adicional.
    if (parsedCharacters != command.size()) {
        return false;
    }

    // Buscar el vehículo.
    Vehicle* vehicle = traffic.getBus(id);

    if (vehicle == nullptr) {
        return false;
    }

    // Comprobar si puede salir.
    if (parking.isFull() || !traffic.canExit(*vehicle)) {
        return false;
    }

    // Parking crea su propia copia polimórfica.
    parking.receiveBus(*vehicle);

    // Eliminar el original del tablero.
    if (!traffic.removeBus(id)) {
        return false;
    }

    // Ejecutar el embarque.
    waitingRoom.freePassager(parking, parking.getScoreManager(), currentGameTime());

    return true;
}

bool Controller::win() const {
    return waitingRoom.bothRowsEmpty();
}

bool Controller::lose() const {
    return !win() && parking.isFull() && !waitingRoom.someoneCanBoard();

}

const ScoreManager& Controller::getScoreManager() const {
    return parking.getScoreManager();
}