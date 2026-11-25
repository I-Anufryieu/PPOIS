#include "ScheduleConflictException.hpp"

ScheduleConflictException::ScheduleConflictException(const std::string& message)
    : TheatreException(message) {}
