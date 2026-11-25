#include "Spectator.hpp"

void TicketOffice::add_ticket(Ticket& ticket_){
    tickets_[ticket_.get_type()].push_back(ticket_);
}

void TicketOffice::open(){
    if(!is_open_) is_open_ = true;
}

void TicketOffice::close(){
    if(is_open_) is_open_ = false;
}

Ticket TicketOffice::sell_ticket(ticket_type type, Seat seat){
    if(sold_seats_.count(seat)){} //exception
    Ticket ticket(static_cast<int>(type), type, seat);
    add_ticket(ticket);
    sold_seats_.insert(seat);
    return ticket;
}