#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "Coordinates.hpp"
#include "DateRange.hpp"
#include "GeoLocation.hpp"
#include "TimeZone.hpp"
#include "WeatherExceptions.hpp"

#include <chrono>
#include <string>

TEST_CASE("Coordinates store latitude, longitude and altitude", "[core]") {
    const Coordinates coordinates(53.9, 27.5667, 220.0);

    REQUIRE(coordinates.latitude() == Approx(53.9));
    REQUIRE(coordinates.longitude() == Approx(27.5667));
    REQUIRE(coordinates.altitude_m() == Approx(220.0));
}

TEST_CASE("Coordinates reject invalid values", "[core]") {
    REQUIRE_THROWS_AS(Coordinates(91.0, 0.0), InvalidCoordinatesException);
    REQUIRE_THROWS_AS(Coordinates(-91.0, 0.0), InvalidCoordinatesException);
    REQUIRE_THROWS_AS(Coordinates(0.0, 181.0), InvalidCoordinatesException);
    REQUIRE_THROWS_AS(Coordinates(0.0, -181.0), InvalidCoordinatesException);
    REQUIRE_THROWS_AS(Coordinates(0.0, 0.0, -501.0), InvalidCoordinatesException);
    REQUIRE_THROWS_AS(Coordinates(0.0, 0.0, 9001.0), InvalidCoordinatesException);
}

TEST_CASE("Coordinates accept boundary values", "[core]") {
    REQUIRE_NOTHROW(Coordinates(90.0, 180.0, 9000.0));
    REQUIRE_NOTHROW(Coordinates(-90.0, -180.0, -500.0));
}

TEST_CASE("Coordinates calculate distance in kilometres", "[core]") {
    const Coordinates origin(0.0, 0.0);
    const Coordinates one_degree_east(0.0, 1.0);
    const Coordinates same_point(0.0, 0.0);

    REQUIRE(origin.distance_to(same_point) == Approx(0.0));
    REQUIRE(origin.distance_to(one_degree_east) == Approx(111.19).epsilon(0.01));
    REQUIRE(one_degree_east.distance_to(origin) == Approx(111.19).epsilon(0.01));
}

TEST_CASE("Coordinates check radius membership", "[core]") {
    const Coordinates origin(0.0, 0.0);
    const Coordinates one_degree_east(0.0, 1.0);

    REQUIRE(one_degree_east.is_within_radius(origin, 200.0));
    REQUIRE_FALSE(one_degree_east.is_within_radius(origin, 50.0));
    REQUIRE_THROWS_AS(one_degree_east.is_within_radius(origin, -1.0),
                      InvalidCoordinatesException);
}

TEST_CASE("Coordinates format degrees, minutes and seconds", "[core]") {
    const Coordinates coordinates(53.9, 27.5667);

    REQUIRE(coordinates.format_dms() == "53d54m0.0s N, 27d34m0.1s E");
    REQUIRE(coordinates.hemisphere() == "N, E");
}

TEST_CASE("Coordinates report southern and western hemispheres", "[core]") {
    const Coordinates coordinates(-33.8688, -70.6693);

    REQUIRE(coordinates.hemisphere() == "S, W");
    REQUIRE(coordinates.format_dms().find("S") != std::string::npos);
    REQUIRE(coordinates.format_dms().find("W") != std::string::npos);
}

TEST_CASE("Time zone stores its name and offset", "[core]") {
    const TimeZone time_zone("Europe/Minsk", 180);

    REQUIRE(time_zone.name() == "Europe/Minsk");
    REQUIRE(time_zone.utc_offset_minutes() == 180);
}

TEST_CASE("Time zone rejects invalid values", "[core]") {
    REQUIRE_THROWS_AS(TimeZone("", 0), InvalidTimeZoneException);
    REQUIRE_THROWS_AS(TimeZone("Invalid", -721), InvalidTimeZoneException);
    REQUIRE_THROWS_AS(TimeZone("Invalid", 841), InvalidTimeZoneException);
}

TEST_CASE("Time zone converts UTC to local time", "[core]") {
    const TimeZone minsk("Europe/Minsk", 180);
    const TimeZone new_york("America/New_York", -300);
    const Timestamp epoch{};

    const Timestamp minsk_local = minsk.local_time(epoch);
    const Timestamp new_york_local = new_york.local_time(epoch);

    const auto minsk_minutes =
        std::chrono::duration_cast<std::chrono::minutes>(minsk_local - epoch);
    const auto new_york_minutes =
        std::chrono::duration_cast<std::chrono::minutes>(new_york_local - epoch);

    REQUIRE(minsk_minutes.count() == 180);
    REQUIRE(new_york_minutes.count() == -300);
}

TEST_CASE("Time zone formats positive, negative and zero offsets", "[core]") {
    REQUIRE(TimeZone("Europe/Minsk", 180).format_offset() == "UTC+03:00");
    REQUIRE(TimeZone("America/New_York", -300).format_offset() == "UTC-05:00");
    REQUIRE(TimeZone("UTC", 0).format_offset() == "UTC+00:00");
    REQUIRE(TimeZone("Asia/Kolkata", 330).format_offset() == "UTC+05:30");
}

TEST_CASE("Time zones compare by name and offset", "[core]") {
    const TimeZone first("Europe/Minsk", 180);
    const TimeZone same("Europe/Minsk", 180);
    const TimeZone other_name("Europe/Moscow", 180);
    const TimeZone other_offset("Europe/Minsk", 120);

    REQUIRE(first.is_same(same));
    REQUIRE_FALSE(first.is_same(other_name));
    REQUIRE_FALSE(first.is_same(other_offset));
}

TEST_CASE("Geo location stores its administrative data", "[core]") {
    const GeoLocation location("Минск", Coordinates(53.9, 27.5667), TimeZone("Europe/Minsk", 180),
                               "Беларусь", "Минская область");

    REQUIRE(location.name() == "Минск");
    REQUIRE(location.country() == "Беларусь");
    REQUIRE(location.region() == "Минская область");
    REQUIRE(location.coordinates().latitude() == Approx(53.9));
    REQUIRE(location.time_zone().name() == "Europe/Minsk");
    REQUIRE(location.describe() == "Минск (Беларусь, Минская область)");
    REQUIRE(location.is_valid());
}

TEST_CASE("Geo location rejects empty administrative fields", "[core]") {
    const Coordinates coordinates(0.0, 0.0);
    const TimeZone utc("UTC", 0);

    REQUIRE_THROWS_AS(GeoLocation("", coordinates, utc, "Страна", "Регион"),
                      InvalidCoordinatesException);
    REQUIRE_THROWS_AS(GeoLocation("Город", coordinates, utc, "", "Регион"),
                      InvalidCoordinatesException);
    REQUIRE_THROWS_AS(GeoLocation("Город", coordinates, utc, "Страна", ""),
                      InvalidCoordinatesException);
}

TEST_CASE("Geo location calculates distance and compares areas", "[core]") {
    const TimeZone utc("UTC", 0);
    const GeoLocation origin("Точка А", Coordinates(0.0, 0.0), utc, "Страна", "Регион");
    const GeoLocation nearby("Точка Б", Coordinates(0.0, 1.0), utc, "Страна", "Регион");
    const GeoLocation other_area("Точка В", Coordinates(0.0, 1.0), utc, "Другая", "Регион");

    REQUIRE(origin.distance_to(nearby) == Approx(111.19).epsilon(0.01));
    REQUIRE(origin.is_same_area(nearby));
    REQUIRE_FALSE(origin.is_same_area(other_area));
}

TEST_CASE("Date range stores its boundaries", "[core]") {
    const Timestamp start{};
    const Timestamp end = start + std::chrono::hours(2);
    const DateRange range(start, end);

    REQUIRE(range.start() == start);
    REQUIRE(range.end() == end);
    REQUIRE(range.duration_hours() == Approx(2.0));
}

TEST_CASE("Date range rejects an inverted period", "[core]") {
    const Timestamp start{};
    const Timestamp end = start + std::chrono::hours(1);

    REQUIRE_THROWS_AS(DateRange(end, start), InvalidDateRangeException);
}

TEST_CASE("Date range checks membership including boundaries", "[core]") {
    const Timestamp start{};
    const Timestamp end = start + std::chrono::hours(2);
    const DateRange range(start, end);

    REQUIRE(range.contains(start));
    REQUIRE(range.contains(start + std::chrono::hours(1)));
    REQUIRE(range.contains(end));
    REQUIRE_FALSE(range.contains(start - std::chrono::minutes(1)));
    REQUIRE_FALSE(range.contains(end + std::chrono::minutes(1)));
}

TEST_CASE("Date range detects overlaps", "[core]") {
    const Timestamp start{};
    const DateRange first(start, start + std::chrono::hours(4));
    const DateRange overlapping(start + std::chrono::hours(2), start + std::chrono::hours(6));
    const DateRange touching(start + std::chrono::hours(4), start + std::chrono::hours(6));
    const DateRange disjoint(start + std::chrono::hours(5), start + std::chrono::hours(7));

    REQUIRE(first.overlaps(overlapping));
    REQUIRE(overlapping.overlaps(first));
    REQUIRE(first.overlaps(touching));
    REQUIRE_FALSE(first.overlaps(disjoint));
    REQUIRE_FALSE(disjoint.overlaps(first));
}

TEST_CASE("Date range splits long periods by day", "[core]") {
    const Timestamp start{};
    const DateRange one_day(start, start + std::chrono::hours(24));
    const DateRange twenty_five_hours(start, start + std::chrono::hours(25));
    const DateRange empty(start, start);

    const auto one_day_parts = one_day.split_by_day();
    const auto twenty_five_hour_parts = twenty_five_hours.split_by_day();
    const auto empty_parts = empty.split_by_day();

    REQUIRE(one_day_parts.size() == 1);
    REQUIRE(one_day_parts.front().duration_hours() == Approx(24.0));
    REQUIRE(twenty_five_hour_parts.size() == 2);
    REQUIRE(twenty_five_hour_parts.front().duration_hours() == Approx(24.0));
    REQUIRE(twenty_five_hour_parts.back().duration_hours() == Approx(1.0));
    REQUIRE(empty_parts.empty());
}

TEST_CASE("Core exceptions derive from WeatherException", "[core]") {
    REQUIRE_THROWS_AS(Coordinates(91.0, 0.0), WeatherException);
    REQUIRE_THROWS_AS(TimeZone("", 0), WeatherException);
    REQUIRE_THROWS_AS(DateRange(Timestamp{}, Timestamp{} - std::chrono::hours(1)),
                      WeatherException);
}
