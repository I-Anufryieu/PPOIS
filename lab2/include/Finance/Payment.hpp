#pragma once

enum class PaymentMethod {
    Cash,
    Card,
    Transfer
};

class Payment {
public:
    Payment(int payment_id, double amount, PaymentMethod method);
    ~Payment() = default;

    void complete();
    void refund();
    bool is_successful() const;

    int get_payment_id() const;
    double get_amount() const;
    PaymentMethod get_method() const;
    bool is_completed() const;
    bool is_refunded() const;

private:
    int payment_id_;
    double amount_;
    PaymentMethod method_;
    bool is_completed_ = false;
    bool is_refunded_ = false;
};
