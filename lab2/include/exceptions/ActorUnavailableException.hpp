#pragma once

#include "TheatreException.hpp"

class ActorUnavailableException : public TheatreException {
public:
    explicit ActorUnavailableException(const std::string& message);
};
