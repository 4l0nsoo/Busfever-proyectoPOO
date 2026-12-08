/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase SceneryWindow. Orquesta la
    ventana gráfica en Allegro 5, la carga de recursos (escenario, sprites,
    fuentes y pistas de audio), las transiciones entre pantallas (inicio,
    selección de nivel, juego activo, pausa, victoria, derrota, clasificación
    y modo multijugador por turnos), así como la entrada unificada por ratón,
    teclado y consola.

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
#include "SceneryWindow.h"
#include "Scenery.h"
#include "SpriteBank.h"
#include "PassengerRenderer.h"
#include "BoardRenderer.h"
#include "ParkingRenderer.h"
#include "PauseButton.h"
#include "menus/MainMenu.h"
#include "menus/PauseMenu.h"
#include "menus/LossMenu.h"
#include "menus/WinMenu.h"
#include "menus/HomeMenu.h"
#include "menus/LeaderboardMenu.h"
#include "menus/NextPlayerMenu.h"
#include "menus/MultiplayerResultsMenu.h"
#include "../Modelo/Leaderboard.h"
#include "LoopingSound.h"
#include "MuteButton.h"
#include "SoundEffect.h"
#include "MciAudio.h"

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <cctype>
#include <exception>
#include <string>
#include <vector>

SceneryWindow::SceneryWindow(
    Controller& controller, const Traffic& traffic, const Queue& queue,
    const WaitingRoom& waitingRoom, const Parking& parking, Console& console,
    const std::string& title, const std::string& backgroundPath,
    const std::string& spritesPath, const std::string& fontPath)
    : controller(controller), traffic(traffic), queue(queue),
      waitingRoom(waitingRoom), parking(parking), console(console),
      title(title), backgroundPath(backgroundPath),
      spritesPath(spritesPath), fontPath(fontPath) {}

bool SceneryWindow::loadLevel(AllegroWindow& window, Difficulty difficulty) {
    try {
        controller.loadLevel(difficulty);
        currentDifficulty = difficulty;
        window.setTitle(title + " - Nivel " +
                        std::to_string(LevelCatalog::getNumber(difficulty)) +
                        " (" + LevelCatalog::getName(difficulty) + ")");
        return true;
    } catch (const std::exception& error) {
        console.printError(error.what());
        return false;
    }
}

bool SceneryWindow::run() {
    AllegroWindow window;
    if (!window.initialize(title)) return false;

    Scenery scenery;
    if (!scenery.loadBackground(backgroundPath)) return false;

    SpriteBank sprites;
    if (!sprites.load(spritesPath)) return false;

    Leaderboard leaderboard("leaderboard.txt");

    HomeMenu homeMenu;
    MainMenu mainMenu;
    PauseMenu pauseMenu;
    WinMenu winMenu;
    LossMenu lossMenu;
    LeaderboardMenu leaderboardMenu(leaderboard);
    NextPlayerMenu nextPlayerMenu;
    MultiplayerResultsMenu resultsMenu;

    homeMenu.loadFonts(fontPath);
    mainMenu.loadFonts(fontPath);
    pauseMenu.loadFonts(fontPath);
    winMenu.loadFonts(fontPath);
    lossMenu.loadFonts(fontPath);
    leaderboardMenu.loadFonts(fontPath);
    nextPlayerMenu.loadFonts(fontPath);
    resultsMenu.loadFonts(fontPath);

    PauseButton pauseButton;
    PassengerRenderer passengers(queue, waitingRoom, sprites);
    BoardRenderer board(traffic, sprites);
    ParkingRenderer parkingView(parking, sprites);

// Música de fondo y sonido de motor en bucle.
    LoopingSound music("assets/sonido/ost/fondo.mp3", "busfever_musica", 600);
    music.initialize();

    LoopingSound engineSound("assets/sonido/efectos/motor.mp3", "busfever_motor", 450);
    // Inicializar el motor, pero no reproducirlo continuamente desde Home.
    // Activarlo solo durante la animacion de salida cuando exista un evento de fin.
    engineSound.initialize();

    // Efectos de sonido puntuales (canales múltiples para no cortarse entre sí).
    SoundEffect boardSound("assets/sonido/efectos/subir_pasajeros.mp3", "busfever_subir_", 680, 0.3, 6);
    boardSound.initialize();

    SoundEffect crashSound("assets/sonido/efectos/crash.mp3", "busfever_crash_", 0, 0.0, 2);
    crashSound.initialize();

    SoundEffect winSound("assets/sonido/efectos/gano.mp3", "busfever_gano_", 0, 0.0, 1);
    winSound.initialize();

    SoundEffect loseSound("assets/sonido/efectos/perdio.mp3", "busfever_perdio_", 0, 0.0, 1);
    loseSound.initialize();

    // Botón para silenciar/activar todo el audio (debajo del botón de pausa).
    MuteButton muteButton;
    bool audioMuted = false;
        
    const std::vector<IRenderable*> homeLayers = {&scenery, &homeMenu};
    const std::vector<IRenderable*> menuLayers = {&scenery, &mainMenu, &muteButton};
    const std::vector<IRenderable*> leaderboardLayers = {&scenery, &leaderboardMenu};
    const std::vector<IRenderable*> playLayers = {&scenery, &passengers, &board, &parkingView, &pauseButton, &muteButton};
    const std::vector<IRenderable*> pausedLayers = {&scenery, &passengers, &board, &parkingView, &pauseButton, &muteButton, &pauseMenu};
    const std::vector<IRenderable*> wonLayers = {&scenery, &passengers, &board, &parkingView, &pauseButton, &muteButton, &winMenu};
    const std::vector<IRenderable*> lostLayers = {&scenery, &passengers, &board, &parkingView, &pauseButton, &muteButton, &lossMenu};
    const std::vector<IRenderable*> nameEntryLayers = {&scenery, &passengers, &board, &parkingView};
    const std::vector<IRenderable*> nextPlayerLayers = {&scenery, &passengers, &board, &parkingView, &nextPlayerMenu};
    const std::vector<IRenderable*> resultsLayers = {&scenery, &passengers, &board, &parkingView, &resultsMenu};
    const std::vector<IRenderable*> pausedUpdates = {&pauseMenu};
    const std::vector<IRenderable*> wonUpdates = {&winMenu};
    const std::vector<IRenderable*> lostUpdates = {&lossMenu};
    const std::vector<IRenderable*> nameEntryUpdates = {};
    const std::vector<IRenderable*> nextPlayerUpdates = {&nextPlayerMenu};
    const std::vector<IRenderable*> resultsUpdates = {&resultsMenu};

    Screen screen = Screen::Home;
    bool levelWon = false;
    bool levelLost = false;
    bool running = true;
    bool redraw = true;

    // La misma partida/Controller se reutiliza: los turnos NO ocurren al mismo tiempo.
    bool multiplayerMode = false;
    int currentPlayer = 1;
    int playerScores[2] = {0, 0};
    int previousScore = 0;
    int floatingPoints = 0;
    double floatingStartTime = 0.0;
    bool floatingActive = false;

    std::string playerName;
    int finalScore = 0;

    ALLEGRO_FONT* scoreFont = al_load_ttf_font(fontPath.c_str(), 26, 0);
    if (!scoreFont) scoreFont = al_create_builtin_font();

    auto showMenuInConsole = [&]() {
        console.printMessage("=== Bus Fever Party! ===");
        console.printMessage("Selecciona modo y dificultad en la ventana.");
    };
    auto showTurnInConsole = [&]() {
        console.printBoard(traffic);
        console.printMessage("Ingrese el ID de un vehiculo o 'salir':");
    };
    auto goToMenu = [&]() {
        music.stop();
        engineSound.setPaused(true);
        screen = Screen::Home;
        multiplayerMode = false;
        currentPlayer = 1;
        playerScores[0] = playerScores[1] = 0;
        levelWon = false;
        levelLost = false;
        floatingActive = false;
        floatingPoints = 0;
        playerName.clear();
        window.setTitle(title);
        window.setPointerCursor(false);
        showMenuInConsole();
    };

    // Inicia un nivel nuevo y reconstruye las personas visibles.
    // El jugador 2 utiliza el nombre original con "2" antes de ".txt".
    auto startLevel = [&](Difficulty difficulty) -> bool {
        bool loaded = false;
        if (multiplayerMode && currentPlayer == 2) {
            std::string path = LevelCatalog::getFilePath(difficulty);
            const std::size_t dot = path.rfind(".txt");
            if (dot == std::string::npos) {
                console.printError("Ruta del nivel sin extension .txt");
                return false;
            }
            path.insert(dot, "2");
            try {
                controller.loadLevel(path);
                currentDifficulty = difficulty;
                window.setTitle(title + " - Jugador 2 - " + LevelCatalog::getName(difficulty));
                loaded = true;
            } catch (const std::exception& error) {
                console.printError(error.what());
                return false;
            }
        } else {
            loaded = loadLevel(window, difficulty);
            if (loaded && multiplayerMode) {
                window.setTitle(title + " - Jugador 1 - " + LevelCatalog::getName(difficulty));
            }
        }
        if (!loaded) return false;

        // Es importante que Controller::loadLevel reinicie el ScoreManager real.
        // Lo reiniciamos aqui tambien para evitar puntos del turno anterior.
        parkingView.reset();
        passengers.syncWithModel();
        const std::string levelName = "Nivel " +
            std::to_string(LevelCatalog::getNumber(difficulty)) +
            " (" + LevelCatalog::getName(difficulty) + ")";
        pauseMenu.setLevelName(levelName);
        winMenu.setLevelName(levelName);
        lossMenu.setLevelName(levelName);
        nextPlayerMenu.setLevelName(levelName);
        screen = Screen::Playing;
        music.play();
        engineSound.stop(); // No dejar un motor heredado de la partida anterior.
        levelWon = levelLost = false;
        previousScore = controller.getScoreManager().getPoints();
        floatingPoints = 0;
        floatingActive = false;
        window.setPointerCursor(false);
        console.printMessage(multiplayerMode
            ? "=== Turno del jugador " + std::to_string(currentPlayer) + " ==="
            : "=== " + levelName + " ===");
        showTurnInConsole();
        redraw = true;
        return true;
    };

    // Unifica la terminacion de partida para mouse y consola.
    auto checkEndGame = [&]() -> bool {
        const bool won = controller.win();
        const bool lost = !won && controller.lose();
        if (!won && !lost) return false;
        levelWon = won;
        levelLost = lost;
        music.stop();
        engineSound.setPaused(true);
        if (won) winSound.play();
        else loseSound.play();

        if (multiplayerMode) {
            playerScores[currentPlayer - 1] = controller.getScoreManager().getPoints();
            if (currentPlayer == 1) {
                nextPlayerMenu.setPlayer1Score(playerScores[0]);
                screen = Screen::NextPlayer;
                window.setTitle(title + " - Turno jugador 2");
            } else {
                resultsMenu.setScores(playerScores[0], playerScores[1]);
                screen = Screen::MultiplayerResults;
                window.setTitle(title + " - Resultados multijugador");
            }
        } else {
            screen = won ? Screen::Won : Screen::Lost;
            window.setTitle(title + (won ? " - Ganaste" : " - Perdiste"));
        }
        if (won) console.printWin();
        else console.printLoss();
        window.setPointerCursor(false);
        redraw = true;
        return true;
    };

    // Entrada unica para los movimientos realizados con clic o consola.
    auto playCommand = [&](const std::string& command) {
        if (screen != Screen::Playing) return;

        // Antes de mover el bus, guarda dónde se ve en el tablero para animar su salida.
        int busId = 0;
        try { busId = std::stoi(command); } catch (...) { busId = 0; }
        int busColor = 0, busLength = 1;
        for (const Vehicle* v : traffic.getBuses()) {
            if (v->getId() == busId) {
                busColor = v->getColor();
                busLength = v->getLength();
            }
        }
        float startX = 0.0f, startY = 0.0f, startAngle = 0.0f, startScale = 1.0f;
        const bool hasPose = busId > 0 &&
            board.vehiclePose(busId, startX, startY, startAngle, startScale);

        const int pointsBefore = controller.getScoreManager().getPoints();
        if (!controller.processCommand(command)) {
            crashSound.play();
            console.printError("ID invalido, vehiculo bloqueado o parking lleno.");
            return;
        }
        if (hasPose) parkingView.startArrival(busId, busColor, busLength, startX, startY, startAngle, startScale);
        passengers.syncWithModel(&parkingView);
        if (controller.getScoreManager().getPoints() > pointsBefore) {
            boardSound.play();
        }
        // No sincronizar de nuevo sin ParkingRenderer: reiniciaria transiciones.
        console.printMessage("Vehiculo enviado al estacionamiento.");
        if (!checkEndGame()) showTurnInConsole();
        redraw = true;
    };

    showMenuInConsole();
    window.startTimer();

    while (running) {
        ALLEGRO_EVENT event;
        window.waitForEvent(event);

        int requestedLevel = 0;
        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        }
        else if (event.type == ALLEGRO_EVENT_MOUSE_AXES) {
            const float x = window.toLogical(event.mouse.x);
            const float y = window.toLogical(event.mouse.y);
            muteButton.setMousePosition(x, y);
            bool pointer = false;

            if (screen == Screen::Home) {
                homeMenu.setMousePosition(x, y);
                pointer = homeMenu.optionAt(x, y) != MenuOption::None;
            } else if (screen == Screen::Menu) {
                mainMenu.setMousePosition(x, y);
                pointer = mainMenu.optionAt(x, y) != MenuOption::None;
            } else if (screen == Screen::Leaderboard) {
                leaderboardMenu.setMousePosition(x, y);
                pointer = leaderboardMenu.optionAt(x, y) != MenuOption::None;
            } else if (screen == Screen::Playing) {
                pauseButton.setMousePosition(x, y);
                pointer = pauseButton.contains(x, y) || board.vehicleAt(x, y) > 0;
            } else if (screen == Screen::Paused) {
                pauseMenu.setMousePosition(x, y);
                pointer = pauseMenu.optionAt(x, y) != MenuOption::None;
            } else if (screen == Screen::Won) {
                winMenu.setMousePosition(x, y);
                pointer = winMenu.optionAt(x, y) != MenuOption::None;
            } else if (screen == Screen::Lost) {
                lossMenu.setMousePosition(x, y);
                pointer = lossMenu.optionAt(x, y) != MenuOption::None;
            } else if (screen == Screen::NextPlayer) {
                nextPlayerMenu.setMousePosition(x, y);
                pointer = nextPlayerMenu.optionAt(x, y) != MenuOption::None;
            } else if (screen == Screen::MultiplayerResults) {
                resultsMenu.setMousePosition(x, y);
                pointer = resultsMenu.optionAt(x, y) != MenuOption::None;
            }
            const bool muteVisible =
                screen == Screen::Menu || screen == Screen::Playing ||
                screen == Screen::Paused || screen == Screen::Won ||
                screen == Screen::Lost;
            if (muteVisible && muteButton.contains(x, y)) pointer = true;
            window.setPointerCursor(pointer);
            redraw = true;
        }
        else if (event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && event.mouse.button == 1) {
            const float x = window.toLogical(event.mouse.x);
            const float y = window.toLogical(event.mouse.y);

            const bool muteVisible =
                screen == Screen::Menu || screen == Screen::Playing ||
                screen == Screen::Paused || screen == Screen::Won ||
                screen == Screen::Lost;

            if (muteVisible && muteButton.contains(x, y)) {
                audioMuted = !audioMuted;
                muteButton.setMuted(audioMuted);
                music.setMuted(audioMuted);
                engineSound.setMuted(audioMuted);
                boardSound.setMuted(audioMuted);
                crashSound.setMuted(audioMuted);
                winSound.setMuted(audioMuted);
                loseSound.setMuted(audioMuted);
            }
            else if (screen == Screen::Home) {
                const MenuOption option = homeMenu.optionAt(x, y);
                if (option == MenuOption::SinglePlayer || option == MenuOption::Multiplayer) {
                    multiplayerMode = (option == MenuOption::Multiplayer);
                    currentPlayer = 1;
                    playerScores[0] = playerScores[1] = 0;
                    screen = Screen::Menu;
                    window.setPointerCursor(false);
                } else if (option == MenuOption::Leaderboard) {
                    leaderboard.load();
                    leaderboardMenu.setLevel(1);
                    screen = Screen::Leaderboard;
                    window.setPointerCursor(false);
                } else if (option == MenuOption::Exit) {
                    running = false;
                }
            }
            else if (screen == Screen::Menu) {
                const MenuOption option = mainMenu.optionAt(x, y);
                if (option == MenuOption::Exit) {
                    goToMenu();
                } else if (option == MenuOption::Level1 || option == MenuOption::Level2 ||
                           option == MenuOption::Level3) {
                    requestedLevel = static_cast<int>(option);
                }
            }
            else if (screen == Screen::Leaderboard) {
                const MenuOption option = leaderboardMenu.optionAt(x, y);
                if (option == MenuOption::Level1) leaderboardMenu.setLevel(1);
                else if (option == MenuOption::Level2) leaderboardMenu.setLevel(2);
                else if (option == MenuOption::Level3) leaderboardMenu.setLevel(3);
                else if (option == MenuOption::Retire) goToMenu();
            }
            else if (screen == Screen::Playing) {
                if (pauseButton.contains(x, y)) {
                    screen = Screen::Paused;
                    music.setPaused(true);
                    engineSound.setPaused(true);
                    console.printMessage("Juego en pausa.");
                    window.setPointerCursor(false);
                } else if (!levelWon && !levelLost) {
                    const int id = board.vehicleAt(x, y);
                    if (id > 0) playCommand(std::to_string(id));
                }
            }
            else if (screen == Screen::Paused) {
                const MenuOption option = pauseMenu.optionAt(x, y);
                if (option == MenuOption::Resume) {
                    screen = Screen::Playing;
                    music.setPaused(false);
                    showTurnInConsole();
                } else if (option == MenuOption::Retire) {
                    goToMenu();
                }
            }
            else if (screen == Screen::Won) {
                const MenuOption option = winMenu.optionAt(x, y);
                if (option == MenuOption::SaveScore) {
                    finalScore = controller.getScoreManager().getPoints();
                    playerName.clear();
                    screen = Screen::NameEntry;
                } else if (option == MenuOption::Restart) {
                    requestedLevel = LevelCatalog::getNumber(currentDifficulty);
                } else if (option == MenuOption::Retire) {
                    goToMenu();
                }
            }
            else if (screen == Screen::Lost) {
                const MenuOption option = lossMenu.optionAt(x, y);
                if (option == MenuOption::Restart) {
                    requestedLevel = LevelCatalog::getNumber(currentDifficulty);
                } else if (option == MenuOption::Retire) {
                    goToMenu();
                }
            }
            else if (screen == Screen::NextPlayer) {
                const MenuOption option = nextPlayerMenu.optionAt(x, y);
                if (option == MenuOption::Resume) {
                    currentPlayer = 2;
                    startLevel(currentDifficulty);
                } else if (option == MenuOption::Retire) {
                    goToMenu();
                }
            }
            else if (screen == Screen::MultiplayerResults) {
                const MenuOption option = resultsMenu.optionAt(x, y);
                if (option == MenuOption::Restart) {
                    currentPlayer = 1;
                    playerScores[0] = playerScores[1] = 0;
                    startLevel(currentDifficulty);
                } else if (option == MenuOption::Retire) {
                    goToMenu();
                }
            }
            redraw = true;
        }
        else if (event.type == ALLEGRO_EVENT_KEY_CHAR && screen == Screen::NameEntry) {
            const int key = event.keyboard.keycode;
            const int c = event.keyboard.unichar;
            if (key == ALLEGRO_KEY_BACKSPACE) {
                if (!playerName.empty()) playerName.pop_back();
            } else if (key == ALLEGRO_KEY_ESCAPE) {
                screen = Screen::Won;
            } else if (key == ALLEGRO_KEY_ENTER || key == ALLEGRO_KEY_PAD_ENTER) {
                if (!playerName.empty()) {
                    if (leaderboard.addScore(playerName, finalScore,
                            LevelCatalog::getNumber(currentDifficulty))) {
                        goToMenu();
                    } else {
                        console.printError("No se pudo guardar el record.");
                    }
                }
            } else if (playerName.size() < 4 &&
                       ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                        (c >= '0' && c <= '9'))) {
                playerName += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            }
            redraw = true;
        }
        else if (event.type == ALLEGRO_EVENT_KEY_DOWN) {
            const int key = event.keyboard.keycode;
            const bool pauseKey = key == ALLEGRO_KEY_ESCAPE || key == ALLEGRO_KEY_P;
            if (screen == Screen::Menu) {
                if (key >= ALLEGRO_KEY_1 && key <= ALLEGRO_KEY_3) {
                    requestedLevel = key - ALLEGRO_KEY_0;
                } else if (key >= ALLEGRO_KEY_PAD_1 && key <= ALLEGRO_KEY_PAD_3) {
                    requestedLevel = key - ALLEGRO_KEY_PAD_0;
                } else if (key == ALLEGRO_KEY_ESCAPE) {
                    goToMenu();
                }
            } else if (screen == Screen::Playing && pauseKey) {
                screen = Screen::Paused;
                music.setPaused(true);
                engineSound.setPaused(true);
            } else if (screen == Screen::Paused && pauseKey) {
                screen = Screen::Playing;
                music.setPaused(false);
                showTurnInConsole();
            } else if (screen == Screen::Leaderboard && key == ALLEGRO_KEY_ESCAPE) {
                goToMenu();
            } else if ((screen == Screen::NextPlayer || screen == Screen::MultiplayerResults)
                       && key == ALLEGRO_KEY_ESCAPE) {
                goToMenu();
            }
            redraw = true;
        }
        else if (event.type == ALLEGRO_EVENT_TIMER) {
            std::string command;
            if (console.tryReadCommand(command)) {
                if (screen == Screen::Menu) {
                    Difficulty chosen;
                    if (command == "salir") goToMenu();
                    else if (command.size() == 1 &&
                             LevelCatalog::fromNumber(command[0] - '0', chosen)) {
                        requestedLevel = command[0] - '0';
                    } else {
                        console.printError("Nivel invalido.");
                    }
                } else if (screen == Screen::Paused) {
                    if (command == "p" || command == "continuar") {
                        screen = Screen::Playing;
                        music.setPaused(false);
                        showTurnInConsole();
                    } else if (command == "salir") {
                        goToMenu();
                    }
                } else if (command == "salir" && screen == Screen::Playing) {
                    goToMenu();
                } else if (screen == Screen::Playing && !command.empty()) {
                    playCommand(command);
                }
            }

            const int currentScore = controller.getScoreManager().getPoints();
            if (screen == Screen::Playing && currentScore > previousScore) {
                floatingPoints = currentScore - previousScore;
                floatingStartTime = al_get_time();
                floatingActive = true;
            }
            previousScore = currentScore;

            const std::vector<IRenderable*>& updates =
                (screen == Screen::Home) ? homeLayers :
                (screen == Screen::Menu) ? menuLayers :
                (screen == Screen::Leaderboard) ? leaderboardLayers :
                (screen == Screen::Playing) ? playLayers :
                (screen == Screen::Paused) ? pausedUpdates :
                (screen == Screen::Won) ? wonUpdates :
                (screen == Screen::Lost) ? lostUpdates :
                (screen == Screen::NameEntry) ? nameEntryUpdates :
                (screen == Screen::NextPlayer) ? nextPlayerUpdates : resultsUpdates;
            for (IRenderable* layer : updates) layer->update(window.getFrameSeconds());
            redraw = true;
        }

        Difficulty difficulty;
        if (LevelCatalog::fromNumber(requestedLevel, difficulty)) {
            startLevel(difficulty);
        }

        if (redraw && window.isEventQueueEmpty()) {
            redraw = false;
            const std::vector<IRenderable*>& layers =
                (screen == Screen::Home) ? homeLayers :
                (screen == Screen::Menu) ? menuLayers :
                (screen == Screen::Leaderboard) ? leaderboardLayers :
                (screen == Screen::Playing) ? playLayers :
                (screen == Screen::Paused) ? pausedLayers :
                (screen == Screen::Won) ? wonLayers :
                (screen == Screen::Lost) ? lostLayers :
                (screen == Screen::NameEntry) ? nameEntryLayers :
                (screen == Screen::NextPlayer) ? nextPlayerLayers : resultsLayers;
            for (const IRenderable* layer : layers) layer->draw();

            if (screen == Screen::NameEntry && scoreFont) {
                al_draw_filled_rounded_rectangle(65, 320, 511, 660, 18, 18,
                                                  al_map_rgb(245, 246, 250));
                al_draw_text(scoreFont, al_map_rgb(40, 52, 82), 288, 350,
                             ALLEGRO_ALIGN_CENTER, "GUARDAR RECORD");
                const std::string pointsText = "Puntos: " + std::to_string(finalScore);
                al_draw_text(scoreFont, al_map_rgb(40, 52, 82), 288, 415,
                             ALLEGRO_ALIGN_CENTER, pointsText.c_str());
                const std::string visibleName = playerName.empty() ? "____" : playerName;
                al_draw_text(scoreFont, al_map_rgb(40, 52, 82), 288, 490,
                             ALLEGRO_ALIGN_CENTER, visibleName.c_str());
                al_draw_text(scoreFont, al_map_rgb(110, 120, 150), 288, 570,
                             ALLEGRO_ALIGN_CENTER, "ENTER: guardar | ESC: cancelar");
            }
            if (screen == Screen::Playing && scoreFont) {
                al_draw_filled_rounded_rectangle(12, 12, 270, 82, 10, 10,
                                                  al_map_rgba(24, 35, 54, 220));
                const std::string pointsText = "Puntos: " +
                    std::to_string(controller.getScoreManager().getPoints());
                al_draw_text(scoreFont, al_map_rgb(255, 255, 255), 25, 30, 0,
                             pointsText.c_str());
                if (floatingActive) {
                    const double elapsed = al_get_time() - floatingStartTime;
                    if (elapsed >= 1.2) {
                        floatingActive = false;
                    } else {
                        const float progress = static_cast<float>(elapsed / 1.2);
                        const float y = 140.0f - progress * 35.0f;
                        const unsigned char alpha = static_cast<unsigned char>(255.0f * (1.0f - progress));
                        const std::string floatingText = "+" + std::to_string(floatingPoints);
                        al_draw_text(scoreFont, al_map_rgba(110, 245, 140, alpha), 25, y, 0,
                                     floatingText.c_str());
                    }
                }
            }
            window.present();
        }
    }

    if (scoreFont) al_destroy_font(scoreFont);
    return true;
}
