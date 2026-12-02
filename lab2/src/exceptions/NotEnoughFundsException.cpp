#include "NotEnoughFundsException.hpp"

NotEnoughFundsException::NotEnoughFundsException(const std::string& message)
    : TheatreException(message) {}
