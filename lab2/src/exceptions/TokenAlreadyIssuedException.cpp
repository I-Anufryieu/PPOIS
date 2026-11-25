#include "TokenAlreadyIssuedException.hpp"

TokenAlreadyIssuedException::TokenAlreadyIssuedException(const std::string& message)
    : TheatreException(message) {}
