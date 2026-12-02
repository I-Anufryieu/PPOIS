#pragma once

#include "TheatreException.hpp"

class PerformanceNotFoundException : public TheatreException {
public:
    explicit PerformanceNotFoundException(const std::string& message);
};
