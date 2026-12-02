#include "TheatreException.hpp"

TheatreException::TheatreException(const std::string& message)
    : std::runtime_error(message) {}
