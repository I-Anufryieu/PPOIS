#include "catch.hpp"

#include "Constants.hpp"
#include "Discount.hpp"
#include "InvalidDiscountException.hpp"
#include "InvalidTicketException.hpp"
#include "PriceCategory.hpp"
#include "TheatreException.hpp"
#include "Ticket.hpp"

TEST_CASE("Price category stores name and base price", "[ticketing]") {
    PriceCategory category("Партер", 1000.0);
    REQUIRE(category.get_name() == "Партер");
    REQUIRE(category.get_base_price() == 1000.0);
}

TEST_CASE("Price category calculates scaled price", "[ticketing]") {
    PriceCategory category("Партер", 1000.0);
    REQUIRE(category.calculate_for_multiplier(1.5) == 1500.0);
    REQUIRE(category.calculate_for_multiplier(0.5) == 500.0);
    REQUIRE_THROWS_AS(category.calculate_for_multiplier(0.0), TheatreException);
    REQUIRE_THROWS_AS(category.calculate_for_multiplier(-1.0), TheatreException);
}

TEST_CASE("Price category changes base price", "[ticketing]") {
    PriceCategory category("Партер", 1000.0);
    category.change_base_price(1200.0);
    REQUIRE(category.get_base_price() == 1200.0);
    REQUIRE_THROWS_AS(category.change_base_price(0.0), TheatreException);
    REQUIRE_THROWS_AS(category.change_base_price(-100.0), TheatreException);
}

TEST_CASE("Price category rejects invalid construction", "[ticketing]") {
    REQUIRE_THROWS_AS(PriceCategory("", 1000.0), TheatreException);
    REQUIRE_THROWS_AS(PriceCategory("Партер", 0.0), TheatreException);
    REQUIRE_THROWS_AS(PriceCategory("Партер", -1.0), TheatreException);
}

TEST_CASE("Discount stores its properties", "[ticketing]") {
    Discount discount("Студенческая", 20, 16);
    REQUIRE(discount.get_name() == "Студенческая");
    REQUIRE(discount.get_percent() == 20);
    REQUIRE(discount.get_min_age() == 16);
    REQUIRE(discount.is_active());
}

TEST_CASE("Discount applies to a price", "[ticketing]") {
    Discount discount("Студенческая", 20, 16);
    REQUIRE(discount.apply_to(1000.0) == Approx(800.0));
    discount.change_percent(0);
    REQUIRE(discount.apply_to(1000.0) == Approx(1000.0));
    discount.change_percent(100);
    REQUIRE(discount.apply_to(1000.0) == Approx(0.0));
}

TEST_CASE("Discount validates its parameters", "[ticketing]") {
    Discount discount("Студенческая", 20, 16);
    REQUIRE_THROWS_AS(discount.apply_to(0.0), TheatreException);
    REQUIRE_THROWS_AS(discount.apply_to(-1.0), TheatreException);
    REQUIRE_THROWS_AS(discount.change_percent(-1), InvalidDiscountException);
    REQUIRE_THROWS_AS(discount.change_percent(101), InvalidDiscountException);
    REQUIRE_THROWS_AS(Discount("", 20, 16), TheatreException);
    REQUIRE_THROWS_AS(Discount("Студенческая", -1, 16), InvalidDiscountException);
    REQUIRE_THROWS_AS(Discount("Студенческая", 101, 16), InvalidDiscountException);
    REQUIRE_THROWS_AS(Discount("Студенческая", 20, -1), TheatreException);
}

TEST_CASE("Discount switches activity", "[ticketing]") {
    Discount discount("Студенческая", 20, 16);
    discount.deactivate();
    REQUIRE_FALSE(discount.is_active());
    REQUIRE_THROWS_AS(discount.deactivate(), TheatreException);
    REQUIRE_THROWS_AS(discount.apply_to(1000.0), InvalidDiscountException);
    discount.activate();
    REQUIRE(discount.is_active());
    REQUIRE_THROWS_AS(discount.activate(), TheatreException);
}

TEST_CASE("Discount checks applicability by age", "[ticketing]") {
    Discount discount("Студенческая", 20, 16);
    REQUIRE(discount.is_applicable(16));
    REQUIRE(discount.is_applicable(30));
    REQUIRE_FALSE(discount.is_applicable(15));
    REQUIRE_THROWS_AS(discount.is_applicable(-1), TheatreException);
    discount.deactivate();
    REQUIRE_FALSE(discount.is_applicable(30));
}

TEST_CASE("Ticket stores its data", "[ticketing]") {
    Ticket ticket(7, "Партер", 3, 12, 1000.0);
    REQUIRE(ticket.get_ticket_id() == 7);
    REQUIRE(ticket.get_zone_name() == "Партер");
    REQUIRE(ticket.get_row() == 3);
    REQUIRE(ticket.get_seat_number() == 12);
    REQUIRE(ticket.get_base_price() == 1000.0);
    REQUIRE(ticket.get_discount_percent() == 0);
    REQUIRE_FALSE(ticket.is_sold());
    REQUIRE_FALSE(ticket.is_valid());
    REQUIRE(ticket.calculate_final_price() == Approx(1000.0));
}

TEST_CASE("Ticket rejects invalid construction", "[ticketing]") {
    REQUIRE_THROWS_AS(Ticket(0, "Партер", 3, 12, 1000.0), InvalidTicketException);
    REQUIRE_THROWS_AS(Ticket(-1, "Партер", 3, 12, 1000.0), InvalidTicketException);
    REQUIRE_THROWS_AS(Ticket(7, "", 3, 12, 1000.0), InvalidTicketException);
    REQUIRE_THROWS_AS(Ticket(7, "Партер", 0, 12, 1000.0), InvalidTicketException);
    REQUIRE_THROWS_AS(Ticket(7, "Партер", 3, 0, 1000.0), InvalidTicketException);
    REQUIRE_THROWS_AS(Ticket(7, "Партер", 3, 12, 0.0), InvalidTicketException);
    REQUIRE_THROWS_AS(Ticket(7, "Партер", 3, 12, -1.0), InvalidTicketException);
}

TEST_CASE("Ticket supports sale and refund", "[ticketing]") {
    Ticket ticket(7, "Партер", 3, 12, 1000.0);
    ticket.sell();
    REQUIRE(ticket.is_sold());
    REQUIRE(ticket.is_valid());
    REQUIRE_THROWS_AS(ticket.sell(), InvalidTicketException);
    ticket.refund();
    REQUIRE_FALSE(ticket.is_sold());
    REQUIRE_FALSE(ticket.is_valid());
    REQUIRE_THROWS_AS(ticket.refund(), InvalidTicketException);
}

TEST_CASE("Ticket applies discount before sale", "[ticketing]") {
    Ticket ticket(7, "Партер", 3, 12, 1000.0);
    Discount discount("Студенческая", 20, 16);
    ticket.apply_discount(discount);
    REQUIRE(ticket.get_discount_percent() == 20);
    REQUIRE(ticket.calculate_final_price() == Approx(800.0));
    ticket.sell();
    REQUIRE(ticket.is_valid());
    REQUIRE_THROWS_AS(ticket.apply_discount(discount), InvalidTicketException);
}

TEST_CASE("Ticket rejects inactive discount", "[ticketing]") {
    Ticket ticket(7, "Партер", 3, 12, 1000.0);
    Discount discount("Студенческая", 20, 16);
    discount.deactivate();
    REQUIRE_THROWS_AS(ticket.apply_discount(discount), InvalidDiscountException);
    REQUIRE(ticket.get_discount_percent() == 0);
}

TEST_CASE("Ticket with full discount is not valid", "[ticketing]") {
    Ticket ticket(7, "Партер", 3, 12, 1000.0);
    Discount discount("Праздничная", theatre::MAX_DISCOUNT_PERCENT, 0);
    ticket.apply_discount(discount);
    REQUIRE(ticket.calculate_final_price() == Approx(0.0));
    ticket.sell();
    REQUIRE(ticket.is_sold());
    REQUIRE_FALSE(ticket.is_valid());
}
