#include "Employee.hpp"

#include "Constants.hpp"
#include "TheatreException.hpp"

#include <utility>

Employee::Employee(int employee_id, std::string full_name, int birth_year, std::string phone,
                   std::string email, std::string position, double salary, int hire_year)
    : Person(std::move(full_name), birth_year, std::move(phone), std::move(email)),
      employee_id_(employee_id),
      position_(std::move(position)),
      salary_(salary),
      hire_year_(hire_year) {
    if (employee_id_ <= 0) {
        throw TheatreException("Идентификатор сотрудника должен быть положительным");
    }
    if (position_.empty()) {
        throw TheatreException("Должность не может быть пустой");
    }
    if (salary_ < 0.0) {
        throw TheatreException("Оклад не может быть отрицательным");
    }
    if (hire_year_ < theatre::MIN_BIRTH_YEAR) {
        throw TheatreException("Год найма вне допустимого диапазона");
    }
}

void Employee::start_shift() {
    if (is_on_shift_) {
        throw TheatreException("Сотрудник уже на смене");
    }
    is_on_shift_ = true;
}

void Employee::end_shift() {
    if (!is_on_shift_) {
        throw TheatreException("Сотрудник не на смене");
    }
    is_on_shift_ = false;
}

void Employee::raise_salary(double percent) {
    if (percent <= 0.0 || percent > theatre::MAX_RAISE_PERCENT) {
        throw TheatreException("Процент повышения вне допустимого диапазона");
    }
    salary_ += salary_ * percent / 100.0;
}

double Employee::calculate_annual_salary() const {
    return salary_ * theatre::MONTHS_PER_YEAR;
}

int Employee::calculate_years_of_service(int current_year) const {
    if (current_year < hire_year_) {
        throw TheatreException("Текущий год не может быть раньше года найма");
    }
    return current_year - hire_year_;
}

int Employee::get_employee_id() const {
    return employee_id_;
}

const std::string& Employee::get_position() const {
    return position_;
}

double Employee::get_salary() const {
    return salary_;
}

int Employee::get_hire_year() const {
    return hire_year_;
}

bool Employee::is_on_shift() const {
    return is_on_shift_;
}
