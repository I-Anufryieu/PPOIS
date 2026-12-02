#pragma once

class Hanger {
public:
    explicit Hanger(int number);
    ~Hanger() = default;

    void hang(int item_id);
    void free();
    bool is_free() const;

    int get_number() const;
    bool is_occupied() const;
    int get_item_id() const;

private:
    int number_;
    bool is_occupied_ = false;
    int item_id_ = 0;
};
