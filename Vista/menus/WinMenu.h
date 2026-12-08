/**
 * @file WinMenu.h
 * @brief Declaración de la clase WinMenu, derivada de MenuPanel.
 *
 * @details
 * Menú emergente que se despliega cuando el jugador completa exitosamente un
 * nivel al embarcar a todos los pasajeros. Hereda de MenuPanel y ofrece las
 * opciones para registrar el puntaje en la tabla de clasificación ("Guardar Record"),
 * repetir el nivel ("Jugar de nuevo") o regresar al inicio ("Menú principal").
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   WinMenu (hereda públicamente de MenuPanel)
 *
 * Responsabilidades:
 *   - Configurar los botones "Guardar Record", "Jugar de nuevo" y "Menú principal".
 *   - Almacenar el nombre del nivel superado para exhibirlo en el encabezado (setLevelName()).
 *   - Renderizar el mensaje de victoria y el pie informativo (drawHeader() / drawFooter()).
 *
 * Colaboradores:
 *   - MenuPanel:
 *       * Clase base de la cual hereda el panel contenedor, fuentes y botones.
 *   - SceneryWindow:
 *       * Activa este menú cuando Controller verifica la condición de victoria.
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

class WinMenu : public MenuPanel {
private:
    std::string levelName;

protected:
    void drawHeader() const override;
    void drawFooter() const override;

public:
    WinMenu();
    void setLevelName(const std::string& name);
};
