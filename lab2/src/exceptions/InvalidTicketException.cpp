#include "InvalidTicketException.hpp"

InvalidTicketException::InvalidTicketException(const std::string& message)
    : TheatreException(message) {}
