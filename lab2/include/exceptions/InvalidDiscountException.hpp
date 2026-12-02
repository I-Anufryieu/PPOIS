#pragma once

#include "TheatreException.hpp"

class InvalidDiscountException : public TheatreException {
public:
    explicit InvalidDiscountException(const std::string& message);
};
