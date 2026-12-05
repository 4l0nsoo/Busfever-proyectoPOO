/**
 * @file LossMenu.h
 * @brief Definición de la clase LossMenu
 *
 * @details
 * Menú que aparece al perder la partida (cuando el parqueadero se llena y
 * no quedan movimientos posibles). Hereda de MenuPanel y ofrece las opciones
 * "Reintentar" y "Menú principal".
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 * Clase:
 *   LossMenu (hereda de MenuPanel)
 *
 * Responsabilidades:
 *  - Crear los botones "Reintentar" y "Menú principal".
 *  - Mostrar el mensaje de derrota y el motivo.
 *
 * Colaboradores:
 *  - MenuPanel: Clase base de la que hereda el panel, los botones y el mouse.
 *  - SceneryWindow: Lo muestra cuando el controlador indica derrota.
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