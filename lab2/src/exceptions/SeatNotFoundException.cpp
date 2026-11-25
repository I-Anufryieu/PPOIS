#include "SeatNotFoundException.hpp"

SeatNotFoundException::SeatNotFoundException(const std::string& message)
    : TheatreException(message) {}
