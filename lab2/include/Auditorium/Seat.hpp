
enum class Seat_category{
    Balcony,
    DressCircle,
    ParterreBoxes,
    RearStalls,
    Stalls
};

class Seat{
private:
    int row_;
    int number_;
    Seat_category seat_category_;
    bool is_issued_;
public:

};