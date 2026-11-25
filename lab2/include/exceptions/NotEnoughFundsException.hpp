#pragma once

#include "TheatreException.hpp"

class NotEnoughFundsException : public TheatreException {
public:
    explicit NotEnoughFundsException(const std::string& message);
};
