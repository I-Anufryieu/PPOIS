#include "TicketOfficeClosedException.hpp"

TicketOfficeClosedException::TicketOfficeClosedException(const std::string& message)
    : TheatreException(message) {}
