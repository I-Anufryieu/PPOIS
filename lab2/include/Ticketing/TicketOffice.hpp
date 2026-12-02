#pragma once

#include "Reservation.hpp"
#include "Ticket.hpp"

#include <string>
#include <vector>

class TicketOffice {
public:
    explicit TicketOffice(std::string name);
    ~TicketOffice() = default;

    void open();
    void close();
    Ticket sell_ticket(const std::string& zone_name, int row, int seat_number, double price);
    void refund_ticket(int ticket_id);
    Reservation make_reservation(const std::string& spectator_name, const std::string& zone_name,
                                 int row, int seat_number);
    void confirm_reservation(int reservation_id);
    void cancel_reservation(int reservation_id);
    int count_sold() const;
    Reservation& find_reservation(int reservation_id);

    const std::string& get_name() const;
    bool is_open() const;
    const std::vector<Ticket>& get_tickets() const;
    const std::vector<Reservation>& get_reservations() const;

private:
    std::string name_;
    bool is_open_ = false;
    std::vector<Ticket> tickets_;
    std::vector<Reservation> reservations_;
    int next_ticket_id_ = 1;
};
