#include "TokenAlreadyLostException.hpp"

TokenAlreadyLostException::TokenAlreadyLostException(const std::string& message)
    : TheatreException(message) {}
