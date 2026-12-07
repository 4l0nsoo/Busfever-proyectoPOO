
#include "Leaderboard.h"

#include <algorithm>
#include <cctype>
#include <fstream>

Leaderboard::Leaderboard(const std::string& path)
    : filePath(path) {
    load();
}

bool Leaderboard::load() {
    entries.clear();

    std::ifstream file(filePath);

    if (!file.is_open()) {
        return false;
    }

    ScoreEntry entry;

    while (file >> entry.name >> entry.points >> entry.level) {
        if (entry.name.empty() || entry.name.size() > 4 ||
            entry.points < 0 || entry.level < 1 ||
            entry.level > 3) {
            continue;
        }

        entries.push_back(entry);
    }

    std::sort(entries.begin(), entries.end(),
        [](const ScoreEntry& a, const ScoreEntry& b) {
            return a.points > b.points;
        });

    return true;
}

bool Leaderboard::save() const {
    std::ofstream file(filePath, std::ios::trunc);

    if (!file.is_open()) {
        return false;
    }

    for (const auto& entry : entries) {
        file << entry.name << ' '
             << entry.points << ' '
             << entry.level << '\n';
    }

    file.flush();
    return file.good();
}

bool Leaderboard::addScore(
    const std::string& name,
    int points,
    int level
) {
    if (name.empty() || name.size() > 4 ||
        points < 0 || level < 1 || level > 3) {
        return false;
    }

    std::string normalized = name;

    for (char& c : normalized) {
        unsigned char uc = static_cast<unsigned char>(c);

        if (!std::isalnum(uc) || uc > 127) {
            return false;
        }

        c = static_cast<char>(std::toupper(uc));
    }

    entries.push_back({normalized, points, level});

    std::sort(entries.begin(), entries.end(),
        [](const ScoreEntry& a, const ScoreEntry& b) {
            return a.points > b.points;
        });

    return save();
}

const std::vector<ScoreEntry>&
Leaderboard::getEntries() const {
    return entries;
}

std::vector<ScoreEntry>
Leaderboard::getScoresByLevel(int level) const {
    std::vector<ScoreEntry> result;

    for (const ScoreEntry& entry : entries) {
        if (entry.level == level) {
            result.push_back(entry);
        }
    }

    return result;
}