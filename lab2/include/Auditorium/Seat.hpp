#pragma once

#include <string>

class Seat {
public:
    Seat(int row, int number);
    ~Seat() = default;

    void reserve();
    void release();
    bool is_available() const;
    std::string get_label() const;

    int get_row() const;
    int get_number() const;

    bool operator<(const Seat& other) const;
    bool operator==(const Seat& other) const;

private:
    int row_;
    int number_;
    bool is_issued_ = false;
};
