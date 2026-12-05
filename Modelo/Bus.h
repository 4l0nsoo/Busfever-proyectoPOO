#pragma once
#include "Vehicle.h"

class Bus : public Vehicle {
public:
    Bus(int id, int color, const std::string& direction, int x, int y);

    Bus* clone() const override;
    int getLength() const override;
};