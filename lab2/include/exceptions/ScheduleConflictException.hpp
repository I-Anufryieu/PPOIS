#pragma once

#include "TheatreException.hpp"

class ScheduleConflictException : public TheatreException {
public:
    explicit ScheduleConflictException(const std::string& message);
};
