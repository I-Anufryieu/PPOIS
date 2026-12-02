#include "catch.hpp"

#include "Auditorium.hpp"
#include "BoxOffice.hpp"
#include "Constants.hpp"
#include "Spectator.hpp"
#include "Stage.hpp"
#include "Stalls.hpp"
#include "Theatre.hpp"
#include "TheatreException.hpp"
#include "Ticket.hpp"
#include "TicketOffice.hpp"
#include "Wardrobe.hpp"
#include "WardrobeRecord.hpp"

#include <memory>

namespace {

Auditorium make_auditorium() {
    auto stage = std::make_shared<Stage>(12.0, 8.0, 6.0);
    Auditorium auditorium("Основной зал", stage);
    auditorium.add_zone(std::make_shared<Stalls>(2, 2));
    return auditorium;
}

TicketOffice make_open_office() {
    TicketOffice office("Касса 1");
    office.open();
    return office;
}

Wardrobe make_open_wardrobe() {
    Wardrobe wardrobe("Гардероб", 2, 2);
    wardrobe.open();
    return wardrobe;
}

BoxOffice make_box_office() {
    return BoxOffice("Кассовый зал");
}

}

TEST_CASE("Spectator stores data and checks adulthood", "[core]") {
    Spectator adult("Анна Смирнова", theatre::ADULT_AGE);
    REQUIRE(adult.get_full_name() == "Анна Смирнова");
    REQUIRE(adult.get_age() == theatre::ADULT_AGE);
    REQUIRE(adult.get_ticket_id() == 0);
    REQUIRE(adult.get_token_number() == 0);
    REQUIRE_FALSE(adult.is_in_hall());
    REQUIRE_FALSE(adult.has_ticket());
    REQUIRE(adult.is_adult());

    Spectator minor("Максим Орлов", theatre::ADULT_AGE - 1);
    REQUIRE_FALSE(minor.is_adult());

    REQUIRE_THROWS_AS(Spectator("", 20), TheatreException);
    REQUIRE_THROWS_AS(Spectator("Анна", -1), TheatreException);
}

TEST_CASE("Spectator buys ticket and manages hall and token state", "[core]") {
    Spectator spectator("Анна Смирнова", 25);
    TicketOffice office = make_open_office();

    REQUIRE_THROWS_AS(spectator.enter_hall(), TheatreException);
    REQUIRE_THROWS_AS(spectator.leave_hall(), TheatreException);

    Ticket ticket = spectator.buy_ticket(office, "Партер", 1, 1, 1200.0);
    REQUIRE(ticket.get_ticket_id() == 1);
    REQUIRE(spectator.get_ticket_id() == 1);
    REQUIRE(spectator.has_ticket());

    spectator.accept_token(4);
    REQUIRE(spectator.get_token_number() == 4);
    REQUIRE_THROWS_AS(spectator.accept_token(0), TheatreException);
    REQUIRE_THROWS_AS(spectator.accept_token(-2), TheatreException);

    spectator.enter_hall();
    REQUIRE(spectator.is_in_hall());
    REQUIRE_THROWS_AS(spectator.enter_hall(), TheatreException);

    spectator.leave_hall();
    REQUIRE_FALSE(spectator.is_in_hall());
    REQUIRE_THROWS_AS(spectator.leave_hall(), TheatreException);
}

TEST_CASE("BoxOffice manages counters and open state", "[core]") {
    BoxOffice box_office = make_box_office();
    REQUIRE(box_office.get_hall_name() == "Кассовый зал");
    REQUIRE(box_office.get_counters().empty());
    REQUIRE_FALSE(box_office.is_open());
    REQUIRE(box_office.count_open_counters() == 0);

    box_office.open();
    REQUIRE(box_office.is_open());
    REQUIRE_THROWS_AS(box_office.open(), TheatreException);
    box_office.close();
    REQUIRE_FALSE(box_office.is_open());
    REQUIRE_THROWS_AS(box_office.close(), TheatreException);
    REQUIRE_THROWS_AS(BoxOffice(""), TheatreException);

    auto first = std::make_shared<TicketOffice>("Касса 1");
    auto second = std::make_shared<TicketOffice>("Касса 2");
    first->open();
    box_office.add_counter(first);
    box_office.add_counter(second);
    REQUIRE(box_office.get_counters().size() == 2);
    REQUIRE(box_office.count_open_counters() == 1);
    REQUIRE_THROWS_AS(box_office.add_counter(nullptr), TheatreException);

    box_office.open_all_counters();
    REQUIRE(box_office.count_open_counters() == 2);
    box_office.close_all_counters();
    REQUIRE(box_office.count_open_counters() == 0);
}

TEST_CASE("Theatre opens, closes and delegates core operations", "[core]") {
    Theatre theatre("Большой театр", make_auditorium(), make_open_office(), make_open_wardrobe(),
                    make_box_office());
    REQUIRE(theatre.get_name() == "Большой театр");
    REQUIRE(theatre.get_auditorium().get_name() == "Основной зал");
    REQUIRE(theatre.get_ticket_office().get_name() == "Касса 1");
    REQUIRE(theatre.get_wardrobe().get_name() == "Гардероб");
    REQUIRE(theatre.get_box_office().get_hall_name() == "Кассовый зал");
    REQUIRE_FALSE(theatre.is_open());
    REQUIRE(theatre.total_capacity() == 4);
    REQUIRE_FALSE(theatre.is_sold_out());

    REQUIRE_THROWS_AS(theatre.sell_ticket("Партер", 1, 1, 1000.0), TheatreException);
    REQUIRE_THROWS_AS(theatre.accept_to_wardrobe(1, "пальто"), TheatreException);
    REQUIRE_THROWS_AS(theatre.close(), TheatreException);

    theatre.open();
    REQUIRE(theatre.is_open());
    REQUIRE_THROWS_AS(theatre.open(), TheatreException);

    Ticket ticket = theatre.sell_ticket("Партер", 1, 1, 1000.0);
    REQUIRE(ticket.is_sold());
    REQUIRE(ticket.get_zone_name() == "Партер");

    WardrobeRecord record = theatre.accept_to_wardrobe(10, "пальто");
    REQUIRE(record.get_item_id() == 10);
    REQUIRE(record.get_token_number() == 1);

    theatre.close();
    REQUIRE_FALSE(theatre.is_open());
    REQUIRE_THROWS_AS(Theatre("", make_auditorium(), make_open_office(), make_open_wardrobe(),
                                make_box_office()),
                      TheatreException);
}