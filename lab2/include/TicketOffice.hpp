#include "Ticket.hpp"
#include <vector>
#include <map>
#include <set>

class Spectator;

class TicketOffice{
private:
    std::map<ticket_type,std::vector<Ticket>> tickets_;
    std::set<Seat> sold_seats_;
    bool is_open_ = false;
public:
    const std::map<ticket_type, std::vector<Ticket>>& get_tickets() const { return tickets_; }
    void add_ticket(Ticket& ticket_);
    void open();
    void close();
    Ticket sell_ticket(ticket_type type, Seat seat);
};