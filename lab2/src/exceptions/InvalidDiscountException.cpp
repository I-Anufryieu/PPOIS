#include "InvalidDiscountException.hpp"

InvalidDiscountException::InvalidDiscountException(const std::string& message)
    : TheatreException(message) {}
