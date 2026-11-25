#pragma once
#include "ClothingItem.hpp"
#include "TicketOffice.hpp"
#include <memory>

class Spectator{
private:
    std::unique_ptr<ClothingItem> clothing_;
    Ticket ticket_;
public:
    void take_clothing(std::unique_ptr<ClothingItem> clothing){ clothing_ = std::move(clothing); }
    std::unique_ptr<ClothingItem> give_clothing() { return std::move(clothing_); }
    Ticket buy_ticket(TicketOffice& office, ticket_type type, Seat seat);
};