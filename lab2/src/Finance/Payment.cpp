#include "Payment.hpp"

#include "PaymentDeclinedException.hpp"
#include "TheatreException.hpp"

Payment::Payment(int payment_id, double amount, PaymentMethod method)
    : payment_id_(payment_id), amount_(amount), method_(method) {
    if (payment_id_ <= 0) {
        throw TheatreException("Идентификатор платежа должен быть положительным");
    }
    if (amount_ <= 0.0) {
        throw TheatreException("Сумма платежа должна быть положительной");
    }
}

void Payment::complete() {
    if (is_completed_) {
        throw PaymentDeclinedException("Платёж уже проведён");
    }
    is_completed_ = true;
}

void Payment::refund() {
    if (!is_completed_) {
        throw PaymentDeclinedException("Нельзя вернуть непроведённый платёж");
    }
    if (is_refunded_) {
        throw PaymentDeclinedException("Платёж уже возвращён");
    }
    is_refunded_ = true;
}

bool Payment::is_successful() const {
    return is_completed_ && !is_refunded_;
}

int Payment::get_payment_id() const {
    return payment_id_;
}

double Payment::get_amount() const {
    return amount_;
}

PaymentMethod Payment::get_method() const {
    return method_;
}

bool Payment::is_completed() const {
    return is_completed_;
}

bool Payment::is_refunded() const {
    return is_refunded_;
}
