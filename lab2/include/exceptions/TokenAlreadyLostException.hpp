#pragma once

#include "TheatreException.hpp"

class TokenAlreadyLostException : public TheatreException {
public:
    explicit TokenAlreadyLostException(const std::string& message);
};
