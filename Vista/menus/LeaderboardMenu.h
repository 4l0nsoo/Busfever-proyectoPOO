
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
