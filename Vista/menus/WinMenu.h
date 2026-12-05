/**
 * @file WinMenu.h
 * @brief Definición de la clase WinMenu
 *
 * @details
 * Menú que aparece al ganar la partida (cuando todos los pasajeros han subido
 * a sus buses). Hereda de MenuPanel todo lo común (panel, botones, mouse) y
 * agrega los botones "Siguiente nivel", "Jugar de nuevo" y "Menú principal".
 *
 * -----------------------------------------------------------------------------
 * Estándar CRC (Clase - Responsabilidad - Colaboración)
 * -----------------------------------------------------------------------------
 * Clase:
 *   WinMenu (hereda de MenuPanel)
 *
 * Responsabilidades:
 *  - Crear los botones de acción tras completar un nivel.
 *  - Mostrar el mensaje de victoria y el nombre del nivel superado.
 *
 * Colaboradores:
 *  - MenuPanel: Clase base de la que hereda el panel, los botones y el mouse.
 *  - SceneryWindow: Lo muestra cuando el controlador indica victoria.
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
