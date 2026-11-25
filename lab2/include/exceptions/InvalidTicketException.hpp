#pragma once

#include "TheatreException.hpp"

class InvalidTicketException : public TheatreException {
public:
    explicit InvalidTicketException(const std::string& message);
};
