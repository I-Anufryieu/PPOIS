#pragma once

#include "TheatreException.hpp"

class NoAvailableTokensException : public TheatreException {
public:
    explicit NoAvailableTokensException(const std::string& message);
};
