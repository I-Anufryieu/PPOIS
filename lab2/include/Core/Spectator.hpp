#pragma once

#include "Ticket.hpp"
#include "TicketOffice.hpp"

#include <string>

class Spectator {
public:
    Spectator(std::string full_name, int age);
    ~Spectator() = default;

    Ticket buy_ticket(TicketOffice& office, const std::string& zone, int row, int seat, double price);
    void accept_token(int token_number);
    void enter_hall();
    void leave_hall();
    bool has_ticket() const;
    bool is_adult() const;

    const std::string& get_full_name() const;
    int get_age() const;
    int get_ticket_id() const;
    int get_token_number() const;
    bool is_in_hall() const;

private:
    std::string full_name_;
    int age_;
    int ticket_id_ = 0;
    int token_number_ = 0;
    bool is_in_hall_ = false;
};