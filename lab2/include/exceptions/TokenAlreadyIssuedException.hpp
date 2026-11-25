#pragma once

#include "TheatreException.hpp"

class TokenAlreadyIssuedException : public TheatreException {
public:
    explicit TokenAlreadyIssuedException(const std::string& message);
};
