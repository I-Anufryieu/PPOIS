#pragma once

#include "Employee.hpp"
#include "Payment.hpp"

#include <string>

class Cashier : public Employee {
public:
    Cashier(int employee_id, std::string full_name, int birth_year, std::string phone,
            std::string email, double salary, int hire_year, double tax_percent);
    ~Cashier() override = default;

    void open_register();
    void close_register();
    void accept_payment(Payment& payment);
    void give_change(double amount);
    double calculate_tax(double amount) const;

    double get_balance() const;
    int get_processed_payments() const;
    bool is_register_open() const;
    double get_tax_percent() const;

private:
    double balance_ = 0.0;
    int processed_payments_ = 0;
    bool is_register_open_ = false;
    double tax_percent_;
};
