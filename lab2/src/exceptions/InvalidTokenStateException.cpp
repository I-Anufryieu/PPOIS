#include "InvalidTokenStateException.hpp"

InvalidTokenStateException::InvalidTokenStateException(const std::string& message)
    : TheatreException(message) {}
