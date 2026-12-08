/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase Leaderboard. Administra la
    lectura y escritura persistente en archivo de texto, la normalización a
    mayúsculas de los nombres de jugadores, el ordenamiento descendente por
    puntaje y el filtrado de registros por nivel.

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