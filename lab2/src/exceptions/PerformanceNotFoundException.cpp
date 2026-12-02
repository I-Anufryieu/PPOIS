#include "PerformanceNotFoundException.hpp"

PerformanceNotFoundException::PerformanceNotFoundException(const std::string& message)
    : TheatreException(message) {}
