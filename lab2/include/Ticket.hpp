#include <Seat.hpp>

enum class ticket_type{
    VIP = 1000,
    COMMON = 500,
    OTHER = 750
};

class Ticket{
private:
    ticket_type type_;
    Seat seat_;
public:
    Ticket(int price,ticket_type type,Seat seat) : type_(type), seat_(seat){}
    ~Ticket() = default;
    float get_price(){ return static_cast<int>(type_); }
    void set_type(ticket_type type){ type_ = type; }
    ticket_type get_type(){ return type_; }
};