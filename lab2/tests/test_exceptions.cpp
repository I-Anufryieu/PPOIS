#include "catch.hpp"

#include "exceptions/ActorUnavailableException.hpp"
#include "exceptions/InvalidDiscountException.hpp"
#include "exceptions/InvalidTicketException.hpp"
#include "exceptions/InvalidTokenStateException.hpp"
#include "exceptions/NoAvailableTokensException.hpp"
#include "exceptions/NotEnoughFundsException.hpp"
#include "exceptions/PaymentDeclinedException.hpp"
#include "exceptions/PerformanceNotFoundException.hpp"
#include "exceptions/ScheduleConflictException.hpp"
#include "exceptions/SeatAlreadySoldException.hpp"
#include "exceptions/SeatNotFoundException.hpp"
#include "exceptions/TheatreException.hpp"
#include "exceptions/TicketOfficeClosedException.hpp"
#include "exceptions/TokenAlreadyIssuedException.hpp"
#include "exceptions/TokenAlreadyLostException.hpp"
#include "exceptions/WardrobeAlreadyClosedException.hpp"

#include <string>

namespace {

template <typename ExceptionType>
void require_theatre_exception(const std::string& message) {
    ExceptionType exception(message);
    REQUIRE(std::string(exception.what()) == message);

    const TheatreException& base_reference = exception;
    REQUIRE(std::string(base_reference.what()) == message);
}

}

TEST_CASE("TheatreException keeps the message", "[exceptions]") {
    TheatreException exception("base failure");
    REQUIRE(std::string(exception.what()) == "base failure");
}

TEST_CASE("ActorUnavailableException keeps the message", "[exceptions]") {
    require_theatre_exception<ActorUnavailableException>("actor is busy");
}

TEST_CASE("InvalidDiscountException keeps the message", "[exceptions]") {
    require_theatre_exception<InvalidDiscountException>("discount is out of range");
}

TEST_CASE("InvalidTicketException keeps the message", "[exceptions]") {
    require_theatre_exception<InvalidTicketException>("ticket is not valid");
}

TEST_CASE("InvalidTokenStateException keeps the message", "[exceptions]") {
    require_theatre_exception<InvalidTokenStateException>("token state is invalid");
}

TEST_CASE("NoAvailableTokensException keeps the message", "[exceptions]") {
    require_theatre_exception<NoAvailableTokensException>("no free tokens");
}

TEST_CASE("NotEnoughFundsException keeps the message", "[exceptions]") {
    require_theatre_exception<NotEnoughFundsException>("not enough funds");
}

TEST_CASE("PaymentDeclinedException keeps the message", "[exceptions]") {
    require_theatre_exception<PaymentDeclinedException>("payment declined");
}

TEST_CASE("PerformanceNotFoundException keeps the message", "[exceptions]") {
    require_theatre_exception<PerformanceNotFoundException>("performance not found");
}

TEST_CASE("ScheduleConflictException keeps the message", "[exceptions]") {
    require_theatre_exception<ScheduleConflictException>("schedule conflict");
}

TEST_CASE("SeatAlreadySoldException keeps the message", "[exceptions]") {
    require_theatre_exception<SeatAlreadySoldException>("seat is already sold");
}

TEST_CASE("SeatNotFoundException keeps the message", "[exceptions]") {
    require_theatre_exception<SeatNotFoundException>("seat not found");
}

TEST_CASE("TicketOfficeClosedException keeps the message", "[exceptions]") {
    require_theatre_exception<TicketOfficeClosedException>("ticket office is closed");
}

TEST_CASE("TokenAlreadyIssuedException keeps the message", "[exceptions]") {
    require_theatre_exception<TokenAlreadyIssuedException>("token is already issued");
}

TEST_CASE("TokenAlreadyLostException keeps the message", "[exceptions]") {
    require_theatre_exception<TokenAlreadyLostException>("token is already lost");
}

TEST_CASE("WardrobeAlreadyClosedException keeps the message", "[exceptions]") {
    require_theatre_exception<WardrobeAlreadyClosedException>("wardrobe is closed");
}
