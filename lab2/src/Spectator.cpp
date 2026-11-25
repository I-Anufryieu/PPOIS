#include "Spectator.hpp"

Ticket Spectator::buy_ticket(TicketOffice& office, ticket_type type, Seat seat){ return office.sell_ticket(*this, type, seat); }