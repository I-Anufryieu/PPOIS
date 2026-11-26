#include "Cashier.hpp"

#include "Constants.hpp"
#include "NotEnoughFundsException.hpp"
#include "PaymentDeclinedException.hpp"
#include "TheatreException.hpp"

#include <utility>

Cashier::Cashier(int employee_id, std::string full_name, int birth_year, std::string phone,
                 std::string email, double salary, int hire_year, double tax_percent)
    : Employee(employee_id, std::move(full_name), birth_year, std::move(phone), std::move(email),
               "Кассир", salary, hire_year),
      tax_percent_(tax_percent) {
    if (tax_percent_ < theatre::MIN_TAX_PERCENT || tax_percent_ > theatre::MAX_TAX_PERCENT) {
        throw TheatreException("Процент налога вне допустимого диапазона");
    }
}

void Cashier::open_register() {
    if (is_register_open_) {
        throw TheatreException("Касса уже открыта");
    }
    is_register_open_ = true;
}

void Cashier::close_register() {
    if (!is_register_open_) {
        throw TheatreException("Касса уже закрыта");
    }
    is_register_open_ = false;
}

void Cashier::accept_payment(Payment& payment) {
    if (!is_register_open_) {
        throw PaymentDeclinedException("Касса закрыта, платёж не может быть принят");
    }
    payment.complete();
    balance_ += payment.get_amount();
    ++processed_payments_;
}

void Cashier::give_change(double amount) {
    if (amount <= 0.0) {
        throw TheatreException("Сумма сдачи должна быть положительной");
    }
    if (amount > balance_) {
        throw NotEnoughFundsException("Недостаточно средств для выдачи сдачи");
    }
    balance_ -= amount;
}

double Cashier::calculate_tax(double amount) const {
    if (amount <= 0.0) {
        throw TheatreException("Сумма для расчёта налога должна быть положительной");
    }
    return amount * tax_percent_ / theatre::PERCENT_SCALE;
}

double Cashier::get_balance() const {
    return balance_;
}

int Cashier::get_processed_payments() const {
    return processed_payments_;
}

bool Cashier::is_register_open() const {
    return is_register_open_;
}

double Cashier::get_tax_percent() const {
    return tax_percent_;
}
