/**
 * @file LeaderboardMenu.h
 * @brief Declaración de la clase LeaderboardMenu, derivada de MenuPanel.
 *
 * @details
 * Representa la vista gráfica de la tabla de clasificación (Top 5 mejores
 * puntajes) filtrada por nivel de dificultad (Fácil, Normal y Difícil).
 * Consulta los registros persistidos en el modelo Leaderboard y permite
 * alternar entre pestañas de dificultad o regresar al menú inicial.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   LeaderboardMenu (hereda públicamente de MenuPanel)
 *
 * Responsabilidades:
 *   - Configurar las pestañas de selección de dificultad y el botón de retorno.
 *   - Gestionar el nivel de dificultad seleccionado actualmente (setLevel() / getLevel()).
 *   - Renderizar la tabla con los 5 mejores puntajes del nivel activo (drawHeader()).
 *   - Dibujar la nota informativa al pie del panel (drawFooter()).
 *
 * Colaboradores:
 *   - MenuPanel:
 *       * Clase base de la cual hereda el panel, las fuentes y los botones interactivos.
 *   - Leaderboard:
 *       * Provee los puntajes ordenados por nivel desde el archivo de récords (solo lectura).
 *   - SceneryWindow:
 *       * Actualiza la pestaña activa y gestiona el regreso al menú de inicio.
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

#include "MenuPanel.h"
#include "../../Modelo/Leaderboard.h"

class LeaderboardMenu : public MenuPanel {
private:
    const Leaderboard& leaderboard;
    int selectedLevel = 1;

protected:
    void drawHeader() const override;
    void drawFooter() const override;

public:
    explicit LeaderboardMenu(const Leaderboard& leaderboard);

    void setLevel(int level);
    int getLevel() const;
};
