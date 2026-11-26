#include "catch.hpp"

#include "Constants.hpp"
#include "InvalidTicketException.hpp"
#include "Reservation.hpp"
#include "TheatreException.hpp"
#include "TicketOffice.hpp"
#include "TicketOfficeClosedException.hpp"

TEST_CASE("Reservation stores its data", "[ticketing]") {
    Reservation reservation(1, "Иванов", "Партер", 3, 12, 24);
    REQUIRE(reservation.get_reservation_id() == 1);
    REQUIRE(reservation.get_spectator_name() == "Иванов");
    REQUIRE(reservation.get_zone_name() == "Партер");
    REQUIRE(reservation.get_row() == 3);
    REQUIRE(reservation.get_seat_number() == 12);
    REQUIRE(reservation.get_hold_hours() == 24);
    REQUIRE_FALSE(reservation.is_confirmed());
}

TEST_CASE("Reservation switches state", "[ticketing]") {
    Reservation reservation(1, "Иванов", "Партер", 3, 12, 24);

    SECTION("confirm") {
        reservation.confirm();
        REQUIRE(reservation.is_confirmed());
        REQUIRE_THROWS_AS(reservation.confirm(), TheatreException);
    }
    SECTION("cancel requires confirmation") {
        REQUIRE_THROWS_AS(reservation.cancel(), TheatreException);
        reservation.confirm();
        reservation.cancel();
        REQUIRE_FALSE(reservation.is_confirmed());
        REQUIRE_THROWS_AS(reservation.cancel(), TheatreException);
    }
}

TEST_CASE("Reservation tracks hold time", "[ticketing]") {
    Reservation reservation(1, "Иванов", "Партер", 3, 12, 24);

    SECTION("expiry boundary") {
        REQUIRE_FALSE(reservation.is_expired(23));
        REQUIRE(reservation.is_expired(24));
        REQUIRE(reservation.is_expired(48));
        REQUIRE_THROWS_AS(reservation.is_expired(-1), TheatreException);
    }
    SECTION("extension") {
        reservation.extend(2);
        REQUIRE(reservation.get_hold_hours() == 26);
        REQUIRE_FALSE(reservation.is_expired(25));
        REQUIRE(reservation.is_expired(26));
        REQUIRE_THROWS_AS(reservation.extend(0), TheatreException);
        REQUIRE_THROWS_AS(reservation.extend(-1), TheatreException);
    }
}

TEST_CASE("Reservation calculates deposit", "[ticketing]") {
    Reservation reservation(1, "Иванов", "Партер", 3, 12, 24);
    double expected = 1000.0 * theatre::RESERVATION_DEPOSIT_PERCENT / theatre::PERCENT_SCALE;
    REQUIRE(reservation.calculate_deposit(1000.0) == Approx(expected));
    REQUIRE_THROWS_AS(reservation.calculate_deposit(0.0), TheatreException);
    REQUIRE_THROWS_AS(reservation.calculate_deposit(-1.0), TheatreException);
}

TEST_CASE("Reservation rejects invalid data", "[ticketing]") {
    struct BadReservation {
        int id;
        const char* name;
        const char* zone;
        int row;
        int seat;
        int hours;
    };
    const BadReservation cases[] = {
        {0, "Иванов", "Партер", 3, 12, 24}, {1, "", "Партер", 3, 12, 24},
        {1, "Иванов", "", 3, 12, 24},       {1, "Иванов", "Партер", 0, 12, 24},
        {1, "Иванов", "Партер", 3, 0, 24},  {1, "Иванов", "Партер", 3, 12, 0},
    };
    for (const auto& item : cases) {
        CAPTURE(item.id, item.name, item.zone, item.row, item.seat, item.hours);
        REQUIRE_THROWS_AS(
            Reservation(item.id, item.name, item.zone, item.row, item.seat, item.hours),
            TheatreException);
    }
}

TEST_CASE("Ticket office opens and closes", "[ticketing]") {
    TicketOffice office("Касса 1");
    REQUIRE(office.get_name() == "Касса 1");
    REQUIRE_FALSE(office.is_open());
    office.open();
    REQUIRE(office.is_open());
    REQUIRE_THROWS_AS(office.open(), TheatreException);
    office.close();
    REQUIRE_FALSE(office.is_open());
    REQUIRE_THROWS_AS(office.close(), TheatreException);
    REQUIRE_THROWS_AS(TicketOffice(""), TheatreException);
}

TEST_CASE("Ticket office sells and refunds tickets", "[ticketing]") {
    TicketOffice office("Касса 1");
    office.open();
    Ticket first = office.sell_ticket("Партер", 3, 12, 1000.0);
    Ticket second = office.sell_ticket("Балкон", 1, 5, 500.0);
    REQUIRE(first.get_ticket_id() == 1);
    REQUIRE(second.get_ticket_id() == 2);
    REQUIRE(first.is_sold());
    REQUIRE(office.get_tickets().size() == 2);
    REQUIRE(office.count_sold() == 2);
    office.refund_ticket(1);
    REQUIRE(office.count_sold() == 1);
    REQUIRE_THROWS_AS(office.refund_ticket(1), InvalidTicketException);
    REQUIRE_THROWS_AS(office.refund_ticket(99), InvalidTicketException);
}

TEST_CASE("Ticket office keeps ticket numbering on failures", "[ticketing]") {
    TicketOffice office("Касса 1");
    office.open();
    office.sell_ticket("Партер", 3, 12, 1000.0);
    REQUIRE_THROWS_AS(office.sell_ticket("Партер", 3, 12, 0.0), InvalidTicketException);
    REQUIRE_THROWS_AS(office.sell_ticket("", 3, 12, 1000.0), InvalidTicketException);
    Ticket next = office.sell_ticket("Партер", 4, 1, 700.0);
    REQUIRE(next.get_ticket_id() == 2);
    REQUIRE(office.get_tickets().size() == 2);
}

TEST_CASE("Closed ticket office blocks client operations", "[ticketing]") {
    TicketOffice office("Касса 1");
    REQUIRE_THROWS_AS(office.sell_ticket("Партер", 3, 12, 1000.0), TicketOfficeClosedException);
    REQUIRE_THROWS_AS(office.refund_ticket(1), TicketOfficeClosedException);
    REQUIRE_THROWS_AS(office.make_reservation("Иванов", "Партер", 3, 12),
                      TicketOfficeClosedException);
    REQUIRE(office.get_tickets().empty());
    REQUIRE(office.get_reservations().empty());
}

TEST_CASE("Ticket office manages reservations", "[ticketing]") {
    TicketOffice office("Касса 1");
    office.open();
    Reservation reservation = office.make_reservation("Иванов", "Партер", 3, 12);
    REQUIRE(reservation.get_reservation_id() == 1);
    REQUIRE(reservation.get_hold_hours() == theatre::DEFAULT_RESERVATION_HOLD_HOURS);
    REQUIRE(office.get_reservations().size() == 1);
    REQUIRE(office.find_reservation(1).get_spectator_name() == "Иванов");
    office.confirm_reservation(1);
    REQUIRE(office.find_reservation(1).is_confirmed());
    office.cancel_reservation(1);
    REQUIRE_FALSE(office.find_reservation(1).is_confirmed());
    REQUIRE_THROWS_AS(office.find_reservation(5), TheatreException);
    REQUIRE_THROWS_AS(office.confirm_reservation(5), TheatreException);
    REQUIRE_THROWS_AS(office.cancel_reservation(5), TheatreException);
}

TEST_CASE("Ticket office numbers reservations", "[ticketing]") {
    TicketOffice office("Касса 1");
    office.open();
    office.make_reservation("Иванов", "Партер", 3, 12);
    REQUIRE_THROWS_AS(office.make_reservation("", "Партер", 3, 12), TheatreException);
    Reservation second = office.make_reservation("Петров", "Балкон", 1, 5);
    REQUIRE(second.get_reservation_id() == 2);
    REQUIRE(office.get_reservations().size() == 2);
}
