#include "catch.hpp"

#include "AuditoriumZone.hpp"
#include "Balcony.hpp"
#include "Box.hpp"
#include "DressCircle.hpp"
#include "ParterreBoxes.hpp"
#include "RearStalls.hpp"
#include "Seat.hpp"
#include "SeatAlreadySoldException.hpp"
#include "SeatNotFoundException.hpp"
#include "SeatRow.hpp"
#include "Stalls.hpp"
#include "TheatreException.hpp"

#include <memory>

namespace {

class EmptyNameZone : public AuditoriumZone {
public:
    explicit EmptyNameZone(int row_count)
        : AuditoriumZone("", row_count, 1) {
    }

    const std::string& get_zone_type() const override {
        static const std::string zone_type = "пустая";
        return zone_type;
    }

    double get_price_multiplier() const override {
        return 1.0;
    }
};

}

TEST_CASE("Seat stores its position", "[auditorium]") {
    Seat seat(3, 7);
    REQUIRE(seat.get_row() == 3);
    REQUIRE(seat.get_number() == 7);
    REQUIRE(seat.is_available());
}

TEST_CASE("Seat renders its label", "[auditorium]") {
    Seat seat(3, 7);
    REQUIRE(seat.get_label() == "Ряд 3, место 7");
}

TEST_CASE("Seat rejects invalid row", "[auditorium]") {
    REQUIRE_THROWS_AS(Seat(0, 7), TheatreException);
    REQUIRE_THROWS_AS(Seat(-1, 7), TheatreException);
}

TEST_CASE("Seat rejects invalid number", "[auditorium]") {
    REQUIRE_THROWS_AS(Seat(3, 0), TheatreException);
    REQUIRE_THROWS_AS(Seat(3, -1), TheatreException);
}

TEST_CASE("Seat reservation lifecycle", "[auditorium]") {
    Seat seat(3, 7);
    seat.reserve();
    REQUIRE_FALSE(seat.is_available());
    seat.release();
    REQUIRE(seat.is_available());
}

TEST_CASE("Seat cannot be reserved twice", "[auditorium]") {
    Seat seat(3, 7);
    seat.reserve();
    REQUIRE_THROWS_AS(seat.reserve(), SeatAlreadySoldException);
}

TEST_CASE("Seat cannot be released when free", "[auditorium]") {
    Seat seat(3, 7);
    REQUIRE_THROWS_AS(seat.release(), TheatreException);
}

TEST_CASE("Seat comparison follows row and number", "[auditorium]") {
    Seat first(1, 5);
    Seat second(2, 1);
    Seat same_row_later(1, 6);
    Seat copy(1, 5);
    REQUIRE(first < second);
    REQUIRE(first < same_row_later);
    REQUIRE_FALSE(second < first);
    REQUIRE(first == copy);
    REQUIRE_FALSE(first == second);
}

TEST_CASE("SeatRow creates its seats", "[auditorium]") {
    SeatRow row(2, 4);
    REQUIRE(row.get_number() == 2);
    REQUIRE(row.get_capacity() == 4);
    REQUIRE(row.get_seats().size() == 4);
    REQUIRE(row.count_available() == 4);
}

TEST_CASE("SeatRow rejects invalid row number", "[auditorium]") {
    REQUIRE_THROWS_AS(SeatRow(0, 4), TheatreException);
}

TEST_CASE("SeatRow rejects invalid seat count", "[auditorium]") {
    REQUIRE_THROWS_AS(SeatRow(2, 0), TheatreException);
}

TEST_CASE("SeatRow finds a seat by number", "[auditorium]") {
    SeatRow row(2, 4);
    Seat& seat = row.find_seat(3);
    REQUIRE(seat.get_row() == 2);
    REQUIRE(seat.get_number() == 3);
}

TEST_CASE("SeatRow reports a missing seat", "[auditorium]") {
    SeatRow row(2, 4);
    REQUIRE_THROWS_AS(row.find_seat(5), SeatNotFoundException);
}

TEST_CASE("SeatRow reserves a seat and counts the rest", "[auditorium]") {
    SeatRow row(2, 4);
    row.reserve_seat(2);
    REQUIRE(row.find_seat(2).is_available() == false);
    REQUIRE(row.count_available() == 3);
}

TEST_CASE("Auditorium zone creates rows", "[auditorium]") {
    Stalls stalls(2, 5);
    REQUIRE(stalls.get_name() == "Партер");
    REQUIRE(stalls.get_row_count() == 2);
    REQUIRE(stalls.get_rows().size() == 2);
    REQUIRE(stalls.get_capacity() == 10);
    REQUIRE(stalls.count_available_seats() == 10);
}

TEST_CASE("Auditorium zone reports its type and multiplier", "[auditorium]") {
    Balcony balcony(1, 3);
    DressCircle dress_circle(1, 3);
    Stalls stalls(1, 3);
    RearStalls rear_stalls(1, 3);
    ParterreBoxes parterre_boxes(1, 3);
    Box box(4, 3);
    REQUIRE(balcony.get_zone_type() == "балкон");
    REQUIRE(dress_circle.get_zone_type() == "бельэтаж");
    REQUIRE(stalls.get_zone_type() == "партер");
    REQUIRE(rear_stalls.get_zone_type() == "задние ряды партера");
    REQUIRE(parterre_boxes.get_zone_type() == "ложи партера");
    REQUIRE(box.get_zone_type() == "ложа");
    REQUIRE(box.get_box_number() == 4);
    REQUIRE(box.get_name() == "Ложа 4");
}

TEST_CASE("Auditorium zone recalculates prices polymorphically", "[auditorium]") {
    std::vector<std::unique_ptr<AuditoriumZone>> zones;
    zones.push_back(std::make_unique<Balcony>(1, 2));
    zones.push_back(std::make_unique<DressCircle>(1, 2));
    zones.push_back(std::make_unique<Stalls>(1, 2));
    zones.push_back(std::make_unique<RearStalls>(1, 2));
    zones.push_back(std::make_unique<ParterreBoxes>(1, 2));
    zones.push_back(std::make_unique<Box>(1, 2));

    REQUIRE(zones[0]->calculate_seat_price(100.0) == 70.0);
    REQUIRE(zones[1]->calculate_seat_price(100.0) == 120.0);
    REQUIRE(zones[2]->calculate_seat_price(100.0) == 150.0);
    REQUIRE(zones[3]->calculate_seat_price(100.0) == 90.0);
    REQUIRE(zones[4]->calculate_seat_price(100.0) == 200.0);
    REQUIRE(zones[5]->calculate_seat_price(100.0) == 250.0);
}

TEST_CASE("Auditorium zone rejects non-positive base price", "[auditorium]") {
    Stalls stalls(1, 2);
    REQUIRE_THROWS_AS(stalls.calculate_seat_price(0.0), TheatreException);
}

TEST_CASE("Auditorium zone rejects an empty name", "[auditorium]") {
    REQUIRE_THROWS_AS(EmptyNameZone(1), TheatreException);
}

TEST_CASE("Auditorium zone rejects invalid dimensions", "[auditorium]") {
    REQUIRE_THROWS_AS(Stalls(0, 2), TheatreException);
    REQUIRE_THROWS_AS(Stalls(1, 0), TheatreException);
}

TEST_CASE("Auditorium zone adds a row", "[auditorium]") {
    Stalls stalls(1, 2);
    stalls.add_row(3);
    REQUIRE(stalls.get_row_count() == 2);
    REQUIRE(stalls.get_capacity() == 5);
    REQUIRE(stalls.get_rows().back().get_number() == 2);
}

TEST_CASE("Auditorium zone rejects an invalid added row", "[auditorium]") {
    Stalls stalls(1, 2);
    REQUIRE_THROWS_AS(stalls.add_row(0), TheatreException);
}

TEST_CASE("ParterreBoxes adds a box", "[auditorium]") {
    ParterreBoxes boxes(1, 2);
    boxes.add_box(4);
    REQUIRE(boxes.get_row_count() == 2);
    REQUIRE(boxes.get_capacity() == 6);
}

TEST_CASE("Box rejects invalid number", "[auditorium]") {
    REQUIRE_THROWS_AS(Box(0, 2), TheatreException);
}

TEST_CASE("Auditorium zone finds and reserves a seat", "[auditorium]") {
    Stalls stalls(2, 3);
    Seat& seat = stalls.find_seat(2, 3);
    REQUIRE(seat.get_row() == 2);
    stalls.reserve_seat(2, 3);
    REQUIRE_FALSE(stalls.find_seat(2, 3).is_available());
    REQUIRE(stalls.count_available_seats() == 5);
}

TEST_CASE("Auditorium zone reports a missing row", "[auditorium]") {
    Stalls stalls(1, 2);
    REQUIRE_THROWS_AS(stalls.find_seat(2, 1), SeatNotFoundException);
}

TEST_CASE("Auditorium zone reports a missing seat", "[auditorium]") {
    Stalls stalls(1, 2);
    REQUIRE_THROWS_AS(stalls.find_seat(1, 3), SeatNotFoundException);
}

TEST_CASE("Auditorium zone becomes full when all seats are sold", "[auditorium]") {
    Stalls stalls(1, 2);
    stalls.reserve_seat(1, 1);
    REQUIRE_FALSE(stalls.is_full());
    stalls.reserve_seat(1, 2);
    REQUIRE(stalls.is_full());
    REQUIRE(stalls.count_available_seats() == 0);
}
