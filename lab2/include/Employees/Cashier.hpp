#include "TicketOffice.hpp"

class Cashier{
private:
    TicketOffice& ticket_office_;
public:
    Cashier(TicketOffice& ticket_office) : ticket_office_(ticket_office){};
    ~Cashier() = default;
    void start_shift(){ ticket_office_.open(); }    
    void end_shift(){ ticket_office_.close(); }
    void sell_ticket();
};



