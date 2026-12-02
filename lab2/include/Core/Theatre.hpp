#pragma once

#include "Auditorium.hpp"
#include "BoxOffice.hpp"
#include "Ticket.hpp"
#include "TicketOffice.hpp"
#include "Wardrobe.hpp"
#include "WardrobeRecord.hpp"

#include <string>

class Theatre {
public:
    Theatre(std::string name, const Auditorium& auditorium, const TicketOffice& ticket_office,
            const Wardrobe& wardrobe, const BoxOffice& box_office);
    ~Theatre() = default;

    void open();
    void close();
    Ticket sell_ticket(const std::string& zone, int row, int seat, double price);
    WardrobeRecord accept_to_wardrobe(int item_id, const std::string& description);
    int total_capacity() const;
    bool is_sold_out() const;

    const std::string& get_name() const;
    const Auditorium& get_auditorium() const;
    const TicketOffice& get_ticket_office() const;
    const Wardrobe& get_wardrobe() const;
    const BoxOffice& get_box_office() const;
    bool is_open() const;

private:
    std::string name_;
    Auditorium auditorium_;
    TicketOffice ticket_office_;
    Wardrobe wardrobe_;
    BoxOffice box_office_;
    bool is_open_ = false;
};