#pragma once

#include "TheatreException.hpp"

class InvalidTokenStateException : public TheatreException {
public:
    explicit InvalidTokenStateException(const std::string& message);
};
