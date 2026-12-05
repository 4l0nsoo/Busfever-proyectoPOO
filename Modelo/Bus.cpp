#include "Bus.h"

Bus::Bus(int id, int color,const std::string& direction, int x, int y)
    : Vehicle(id, 40, color, direction, x, y) {}

Bus* Bus::clone() const {
    return new Bus(*this);
}

int Bus::getLength() const {
    return 3;
}