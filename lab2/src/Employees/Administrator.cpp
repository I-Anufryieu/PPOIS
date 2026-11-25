#include "Administrator.hpp"

#include "TheatreException.hpp"

#include <utility>

Administrator::Administrator(int employee_id, std::string full_name, int birth_year,
                             std::string phone, std::string email, double salary, int hire_year,
                             int managed_halls)
    : Employee(employee_id, std::move(full_name), birth_year, std::move(phone),
               std::move(email), "Администратор", salary, hire_year),
      managed_halls_(managed_halls) {
    if (managed_halls_ < 0) {
        throw TheatreException("Количество залов не может быть отрицательным");
    }
}

bool Administrator::can_manage_halls(int required_halls) const {
    if (required_halls <= 0) {
        throw TheatreException("Требуемое количество залов должно быть положительным");
    }
    return managed_halls_ >= required_halls;
}

void Administrator::assign_task(const std::string& task) {
    if (task.empty()) {
        throw TheatreException("Задача не может быть пустой");
    }
    if (!is_available_) {
        throw TheatreException("Администратор уже занят задачей");
    }
    is_available_ = false;
    current_task_ = task;
}

void Administrator::complete_task() {
    if (is_available_) {
        throw TheatreException("Администратор не занят задачей");
    }
    is_available_ = true;
    current_task_.clear();
}

void Administrator::add_hall() {
    ++managed_halls_;
}

int Administrator::get_managed_halls() const {
    return managed_halls_;
}

bool Administrator::is_available() const {
    return is_available_;
}

const std::string& Administrator::get_current_task() const {
    return current_task_;
}
