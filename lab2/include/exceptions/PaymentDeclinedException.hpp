#pragma once

#include "TheatreException.hpp"

class PaymentDeclinedException : public TheatreException {
public:
    explicit PaymentDeclinedException(const std::string& message);
};
