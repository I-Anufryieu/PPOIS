#include "PaymentDeclinedException.hpp"

PaymentDeclinedException::PaymentDeclinedException(const std::string& message)
    : TheatreException(message) {}
