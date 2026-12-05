#pragma once
#include "Vehicle.h"

class Van : public Vehicle {
public:
    // Un Vanro siempre tiene capacidad 16: no se pasa por parámetro.
    Van(int id, int color, const std::string& direction, int x, int y);

    int getLength() const override;

    Van* clone() const override;
};