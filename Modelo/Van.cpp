#include "Van.h"

Van::Van(int id, int color, const std::string& direction, int x, int y)
    : Vehicle(id, 24, color, direction, x, y) {}

Van* Van::clone() const {
    return new Van(*this);
}

int Van::getLength() const {
    return 2;
}