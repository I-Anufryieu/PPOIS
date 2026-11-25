#pragma once

#include "TheatreException.hpp"

class SeatNotFoundException : public TheatreException {
public:
    explicit SeatNotFoundException(const std::string& message);
};
