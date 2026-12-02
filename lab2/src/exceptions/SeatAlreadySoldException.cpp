#include "SeatAlreadySoldException.hpp"

SeatAlreadySoldException::SeatAlreadySoldException(const std::string& message)
    : TheatreException(message) {}
