
#pragma once
#include "MenuPanel.h"

class HomeMenu : public MenuPanel {
protected:
    void drawHeader() const override;
    void drawFooter() const override;

public:
    HomeMenu();
};
