#pragma once

#include "TheatreException.hpp"

class WardrobeAlreadyClosedException : public TheatreException {
public:
    explicit WardrobeAlreadyClosedException(const std::string& message);
};
