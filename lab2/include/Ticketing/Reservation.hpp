#pragma once

#include <string>

class Reservation {
public:
    Reservation(int reservation_id, std::string spectator_name, std::string zone_name, int row,
                int seat_number, int hold_hours);
    ~Reservation() = default;

    void confirm();
    void cancel();
    void extend(int hours);
    bool is_expired(int elapsed_hours) const;
    double calculate_deposit(double price) const;

    int get_reservation_id() const;
    const std::string& get_spectator_name() const;
    const std::string& get_zone_name() const;
    int get_row() const;
    int get_seat_number() const;
    bool is_confirmed() const;
    int get_hold_hours() const;

private:
    int reservation_id_;
    std::string spectator_name_;
    std::string zone_name_;
    int row_;
    int seat_number_;
    bool is_confirmed_ = false;
    int hold_hours_;
};
