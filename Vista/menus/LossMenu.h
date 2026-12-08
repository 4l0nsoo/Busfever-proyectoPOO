/**
 * @file LossMenu.h
 * @brief Declaración de la clase LossMenu, derivada de MenuPanel.
 *
 * @details
 * Menú emergente que se despliega cuando el jugador pierde la partida debido a
 * que el parqueadero se llena sin movimientos válidos disponibles. Hereda de
 * MenuPanel y ofrece las opciones para reintentar el nivel o volver al inicio.
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 *
 * Clase:
 *   LossMenu (hereda públicamente de MenuPanel)
 *
 * Responsabilidades:
 *   - Configurar los botones de acción "Reintentar" y "Menú principal" (LossMenu()).
 *   - Almacenar el nombre del nivel actual para mostrarlo en el encabezado (setLevelName()).
 *   - Renderizar el mensaje de derrota y el motivo del bloqueo (drawHeader() / drawFooter()).
 *
 * Colaboradores:
 *   - MenuPanel:
 *       * Clase base que gestiona el panel contenedor, las fuentes y los botones.
 *   - SceneryWindow:
 *       * Configura el nombre del nivel y muestra este menú cuando Controller reporta derrota.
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

class LossMenu : public MenuPanel {
private:
    std::string levelName;

protected:
    void drawHeader() const override;
    void drawFooter() const override;

public:
    LossMenu();
    void setLevelName(const std::string& name);
};