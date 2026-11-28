#pragma once

#include <string>
#include <vector>

class FinancialReport {
public:
    explicit FinancialReport(std::string title);
    ~FinancialReport() = default;

    void add_income(double amount);
    void add_expense(double amount);
    void add_refund(double amount);
    double calculate_profit() const;
    bool is_profitable() const;

    const std::string& get_title() const;
    double get_income() const;
    double get_expenses() const;
    double get_refunds() const;
    const std::vector<std::string>& get_operations() const;

private:
    std::string title_;
    double income_ = 0.0;
    double expenses_ = 0.0;
    double refunds_ = 0.0;
    std::vector<std::string> operations_;
};
