#include "FinancialReport.hpp"

#include "TheatreException.hpp"

#include <utility>

FinancialReport::FinancialReport(std::string title) : title_(std::move(title)) {
    if (title_.empty()) {
        throw TheatreException("Название отчёта не может быть пустым");
    }
}

void FinancialReport::add_income(double amount) {
    if (amount <= 0.0) {
        throw TheatreException("Сумма дохода должна быть положительной");
    }
    income_ += amount;
    operations_.push_back("Доход: " + std::to_string(amount));
}

void FinancialReport::add_expense(double amount) {
    if (amount <= 0.0) {
        throw TheatreException("Сумма расхода должна быть положительной");
    }
    expenses_ += amount;
    operations_.push_back("Расход: " + std::to_string(amount));
}

void FinancialReport::add_refund(double amount) {
    if (amount <= 0.0) {
        throw TheatreException("Сумма возврата должна быть положительной");
    }
    refunds_ += amount;
    operations_.push_back("Возврат: " + std::to_string(amount));
}

double FinancialReport::calculate_profit() const {
    return income_ - expenses_ - refunds_;
}

bool FinancialReport::is_profitable() const {
    return calculate_profit() > 0.0;
}

const std::string& FinancialReport::get_title() const {
    return title_;
}

double FinancialReport::get_income() const {
    return income_;
}

double FinancialReport::get_expenses() const {
    return expenses_;
}

double FinancialReport::get_refunds() const {
    return refunds_;
}

const std::vector<std::string>& FinancialReport::get_operations() const {
    return operations_;
}
