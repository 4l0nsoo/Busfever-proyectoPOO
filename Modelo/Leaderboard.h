
#pragma once

#include <string>
#include <vector>

struct ScoreEntry {
    std::string name;
    int points;
    int level;
};

class Leaderboard {
private:
    std::vector<ScoreEntry> entries;
    std::string filePath;

public:
    explicit Leaderboard(
        const std::string& path = "leaderboard.txt"
    );

    bool load();
    bool save() const;

    bool addScore(
        const std::string& name,
        int points,
        int level
    );

    const std::vector<ScoreEntry>& getEntries() const;
    std::vector<ScoreEntry> getScoresByLevel(int level) const;
};
