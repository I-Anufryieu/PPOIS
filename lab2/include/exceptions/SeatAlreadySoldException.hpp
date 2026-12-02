#pragma once

#include "TheatreException.hpp"

class SeatAlreadySoldException : public TheatreException {
public:
    explicit SeatAlreadySoldException(const std::string& message);
};
