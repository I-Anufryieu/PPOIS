#include "catch.hpp"

#include "Cashier.hpp"
#include "Constants.hpp"
#include "FinancialReport.hpp"
#include "NotEnoughFundsException.hpp"
#include "Payment.hpp"
#include "PaymentDeclinedException.hpp"
#include "TheatreException.hpp"

#include <string>

namespace {

Cashier make_cashier(double tax_percent = 13.0) {
    return Cashier(5, "Петров Пётр", 1990, "+79000000005", "cashier@theatre.ru", 50000.0, 2020,
                   tax_percent);
}

}

TEST_CASE("Payment stores its data", "[finance]") {
    Payment payment(1, 1500.0, PaymentMethod::Card);
    REQUIRE(payment.get_payment_id() == 1);
    REQUIRE(payment.get_amount() == 1500.0);
    REQUIRE(payment.get_method() == PaymentMethod::Card);
    REQUIRE_FALSE(payment.is_completed());
    REQUIRE_FALSE(payment.is_refunded());
    REQUIRE_FALSE(payment.is_successful());
}

TEST_CASE("Payment rejects invalid data", "[finance]") {
    struct BadPayment {
        int id;
        double amount;
    };
    const BadPayment cases[] = {{0, 1000.0}, {-1, 1000.0}, {1, 0.0}, {1, -1.0}};
    for (const auto& item : cases) {
        CAPTURE(item.id, item.amount);
        REQUIRE_THROWS_AS(Payment(item.id, item.amount, PaymentMethod::Cash), TheatreException);
    }
}

TEST_CASE("Payment goes through completion and refund", "[finance]") {
    Payment payment(1, 1500.0, PaymentMethod::Transfer);

    SECTION("completion") {
        payment.complete();
        REQUIRE(payment.is_completed());
        REQUIRE(payment.is_successful());
        REQUIRE_THROWS_AS(payment.complete(), PaymentDeclinedException);
    }
    SECTION("refund requires completion") {
        REQUIRE_THROWS_AS(payment.refund(), PaymentDeclinedException);
        payment.complete();
        payment.refund();
        REQUIRE(payment.is_refunded());
        REQUIRE_FALSE(payment.is_successful());
        REQUIRE_THROWS_AS(payment.refund(), PaymentDeclinedException);
    }
    SECTION("completion after refund") {
        payment.complete();
        payment.refund();
        REQUIRE_THROWS_AS(payment.complete(), PaymentDeclinedException);
    }
}

TEST_CASE("Cashier opens and closes the register", "[finance]") {
    Cashier cashier = make_cashier();
    REQUIRE(cashier.get_position() == "Кассир");
    REQUIRE(cashier.get_balance() == 0.0);
    REQUIRE(cashier.get_processed_payments() == 0);
    REQUIRE_FALSE(cashier.is_register_open());
    cashier.open_register();
    REQUIRE(cashier.is_register_open());
    REQUIRE_THROWS_AS(cashier.open_register(), TheatreException);
    cashier.close_register();
    REQUIRE_FALSE(cashier.is_register_open());
    REQUIRE_THROWS_AS(cashier.close_register(), TheatreException);
}

TEST_CASE("Cashier accepts payments", "[finance]") {
    Cashier cashier = make_cashier();
    Payment payment(1, 1500.0, PaymentMethod::Cash);
    cashier.open_register();
    cashier.accept_payment(payment);
    REQUIRE(payment.is_completed());
    REQUIRE(cashier.get_balance() == 1500.0);
    REQUIRE(cashier.get_processed_payments() == 1);
    Payment second(2, 500.0, PaymentMethod::Card);
    cashier.accept_payment(second);
    REQUIRE(cashier.get_balance() == 2000.0);
    REQUIRE(cashier.get_processed_payments() == 2);
}

TEST_CASE("Cashier declines payments in a closed register", "[finance]") {
    Cashier cashier = make_cashier();
    Payment payment(1, 1500.0, PaymentMethod::Cash);
    REQUIRE_THROWS_AS(cashier.accept_payment(payment), PaymentDeclinedException);
    REQUIRE_FALSE(payment.is_completed());
    REQUIRE(cashier.get_balance() == 0.0);
}

TEST_CASE("Cashier keeps balance on repeated payment", "[finance]") {
    Cashier cashier = make_cashier();
    Payment payment(1, 1500.0, PaymentMethod::Card);
    cashier.open_register();
    cashier.accept_payment(payment);
    REQUIRE_THROWS_AS(cashier.accept_payment(payment), PaymentDeclinedException);
    REQUIRE(cashier.get_balance() == 1500.0);
    REQUIRE(cashier.get_processed_payments() == 1);
}

TEST_CASE("Cashier gives change", "[finance]") {
    Cashier cashier = make_cashier();
    Payment payment(1, 1500.0, PaymentMethod::Cash);
    cashier.open_register();
    cashier.accept_payment(payment);
    cashier.give_change(500.0);
    REQUIRE(cashier.get_balance() == 1000.0);
    REQUIRE_THROWS_AS(cashier.give_change(2000.0), NotEnoughFundsException);
    REQUIRE(cashier.get_balance() == 1000.0);
    REQUIRE_THROWS_AS(cashier.give_change(0.0), TheatreException);
    REQUIRE_THROWS_AS(cashier.give_change(-1.0), TheatreException);
}

TEST_CASE("Cashier calculates tax", "[finance]") {
    Cashier cashier = make_cashier(13.0);
    REQUIRE(cashier.get_tax_percent() == 13.0);
    REQUIRE(cashier.calculate_tax(1000.0) == Approx(130.0));
    REQUIRE_THROWS_AS(cashier.calculate_tax(0.0), TheatreException);
    REQUIRE_THROWS_AS(cashier.calculate_tax(-1.0), TheatreException);
    REQUIRE_THROWS_AS(make_cashier(-1.0), TheatreException);
    REQUIRE_THROWS_AS(make_cashier(101.0), TheatreException);
}

TEST_CASE("Financial report accumulates operations", "[finance]") {
    FinancialReport report("Итоги месяца");
    REQUIRE(report.get_title() == "Итоги месяца");
    REQUIRE(report.get_income() == 0.0);
    REQUIRE(report.get_expenses() == 0.0);
    REQUIRE(report.get_refunds() == 0.0);
    REQUIRE(report.get_operations().empty());
    REQUIRE_FALSE(report.is_profitable());
    report.add_income(5000.0);
    report.add_income(2500.0);
    report.add_expense(1000.0);
    REQUIRE(report.get_income() == 7500.0);
    REQUIRE(report.get_expenses() == 1000.0);
    REQUIRE(report.calculate_profit() == 6500.0);
    REQUIRE(report.is_profitable());
    REQUIRE(report.get_operations().size() == 3);
    REQUIRE(report.get_operations().front() == "Доход: 5000.000000");
}

TEST_CASE("Financial report detects loss", "[finance]") {
    FinancialReport report("Итоги месяца");
    report.add_expense(1000.0);
    REQUIRE(report.calculate_profit() == -1000.0);
    REQUIRE_FALSE(report.is_profitable());
    REQUIRE_THROWS_AS(report.add_income(0.0), TheatreException);
    REQUIRE_THROWS_AS(report.add_income(-1.0), TheatreException);
    REQUIRE_THROWS_AS(report.add_expense(0.0), TheatreException);
    REQUIRE_THROWS_AS(report.add_expense(-1.0), TheatreException);
    REQUIRE_THROWS_AS(FinancialReport(""), TheatreException);
}

TEST_CASE("Financial report accounts for refunds", "[finance]") {
    FinancialReport report("Итоги месяца");
    report.add_income(1000.0);
    report.add_refund(400.0);
    REQUIRE(report.get_income() == 1000.0);
    REQUIRE(report.get_expenses() == 0.0);
    REQUIRE(report.get_refunds() == 400.0);
    REQUIRE(report.calculate_profit() == 600.0);
    REQUIRE(report.is_profitable());
    REQUIRE(report.get_operations().back() == "Возврат: 400.000000");
    REQUIRE_THROWS_AS(report.add_refund(0.0), TheatreException);
    REQUIRE_THROWS_AS(report.add_refund(-1.0), TheatreException);
}

TEST_CASE("Financial report loses profit after full refund", "[finance]") {
    FinancialReport report("Итоги месяца");
    report.add_income(100.0);
    report.add_refund(100.0);
    REQUIRE(report.calculate_profit() == 0.0);
    REQUIRE_FALSE(report.is_profitable());
}
