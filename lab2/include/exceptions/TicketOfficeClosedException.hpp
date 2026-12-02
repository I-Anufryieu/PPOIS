#pragma once

#include "TheatreException.hpp"

class TicketOfficeClosedException : public TheatreException {
public:
    explicit TicketOfficeClosedException(const std::string& message);
};
