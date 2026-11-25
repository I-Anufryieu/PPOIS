#include "NoAvailableTokensException.hpp"

NoAvailableTokensException::NoAvailableTokensException(const std::string& message)
    : TheatreException(message) {}
