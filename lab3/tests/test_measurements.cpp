#include "catch.hpp"

#include "Temperature.hpp"
#include "WeatherExceptions.hpp"
#include "Wind.hpp"

#include <limits>

TEST_CASE("Temperature stores Celsius and converts units", "[measurements]") {
    const Temperature freezing(0.0);
    const Temperature warm(30.0);

    REQUIRE(freezing.celsius() == Approx(0.0));
    REQUIRE(freezing.to_fahrenheit() == Approx(32.0));
    REQUIRE(freezing.to_kelvin() == Approx(273.15));
    REQUIRE(warm.to_fahrenheit() == Approx(86.0));
    REQUIRE(warm.to_kelvin() == Approx(303.15));
}

TEST_CASE("Temperature converts from Fahrenheit", "[measurements]") {
    const Temperature freezing = Temperature::from_fahrenheit(32.0);
    const Temperature equal_scales = Temperature::from_fahrenheit(-40.0);
    const Temperature warm = Temperature::from_fahrenheit(122.0);

    REQUIRE(freezing.celsius() == Approx(0.0));
    REQUIRE(equal_scales.celsius() == Approx(-40.0));
    REQUIRE(warm.celsius() == Approx(50.0));
}

TEST_CASE("Temperature detects freezing and classifies values", "[measurements]") {
    REQUIRE(Temperature(-5.0).is_freezing());
    REQUIRE(Temperature(0.0).is_freezing());
    REQUIRE_FALSE(Temperature(0.1).is_freezing());

    REQUIRE(Temperature(-5.0).classify() == "freezing");
    REQUIRE(Temperature(5.0).classify() == "cold");
    REQUIRE(Temperature(15.0).classify() == "mild");
    REQUIRE(Temperature(25.0).classify() == "warm");
    REQUIRE(Temperature(35.0).classify() == "hot");
}

TEST_CASE("Temperature rejects invalid values", "[measurements]") {
    REQUIRE_THROWS_AS(Temperature(-274.0), InvalidMeasurementException);
    REQUIRE_THROWS_AS(Temperature(61.0), InvalidMeasurementException);
    REQUIRE_THROWS_AS(Temperature(std::numeric_limits<double>::quiet_NaN()),
                      InvalidMeasurementException);
}

TEST_CASE("Temperature feels colder when wind chill applies", "[measurements]") {
    const Temperature cold(0.0);
    const Temperature warm(15.0);
    const Wind strong_wind(10.0, 90.0);
    const Wind calm_wind(4.0, 90.0);

    REQUIRE(cold.feels_like(strong_wind) < cold.celsius());
    REQUIRE(warm.feels_like(strong_wind) == Approx(warm.celsius()));
    REQUIRE(cold.feels_like(calm_wind) == Approx(cold.celsius()));
}

TEST_CASE("Wind stores speed and direction", "[measurements]") {
    const Wind wind(7.5, 180.0);

    REQUIRE(wind.speed_mps() == Approx(7.5));
    REQUIRE(wind.direction_degrees() == Approx(180.0));
}

TEST_CASE("Wind rejects invalid values", "[measurements]") {
    REQUIRE_THROWS_AS(Wind(-1.0, 0.0), InvalidMeasurementException);
    REQUIRE_THROWS_AS(Wind(121.0, 0.0), InvalidMeasurementException);
    REQUIRE_THROWS_AS(Wind(1.0, -1.0), InvalidMeasurementException);
    REQUIRE_THROWS_AS(Wind(1.0, 360.0), InvalidMeasurementException);
    REQUIRE_THROWS_AS(Wind(std::numeric_limits<double>::quiet_NaN(), 0.0),
                      InvalidMeasurementException);
    REQUIRE_THROWS_AS(Wind(1.0, std::numeric_limits<double>::quiet_NaN()),
                      InvalidMeasurementException);
}

TEST_CASE("Wind calculates Beaufort scale", "[measurements]") {
    REQUIRE(Wind(0.0, 0.0).beaufort_scale() == 0);
    REQUIRE(Wind(0.2, 0.0).beaufort_scale() == 0);
    REQUIRE(Wind(0.3, 0.0).beaufort_scale() == 1);
    REQUIRE(Wind(5.0, 0.0).beaufort_scale() == 3);
    REQUIRE(Wind(33.0, 0.0).beaufort_scale() == 12);
}

TEST_CASE("Wind detects gusts", "[measurements]") {
    REQUIRE_FALSE(Wind(14.9, 0.0).is_gust());
    REQUIRE(Wind(15.0, 0.0).is_gust());
    REQUIRE(Wind(20.0, 0.0).is_gust());
}

TEST_CASE("Wind chill matches temperature feels-like", "[measurements]") {
    const Temperature cold(0.0);
    const Temperature warm(15.0);
    const Wind strong_wind(10.0, 90.0);
    const Wind calm_wind(4.0, 90.0);

    REQUIRE(strong_wind.chill(cold) == Approx(cold.feels_like(strong_wind)));
    REQUIRE(strong_wind.chill(cold) < cold.celsius());
    REQUIRE(strong_wind.chill(warm) == Approx(warm.celsius()));
    REQUIRE(calm_wind.chill(cold) == Approx(cold.celsius()));
}

TEST_CASE("Wind rotates direction and wraps around", "[measurements]") {
    const Wind wind(10.0, 350.0);
    const Wind wrapped = wind.rotate(20.0);
    const Wind negative = Wind(10.0, 10.0).rotate(-20.0);
    const Wind full_circle = Wind(10.0, 0.0).rotate(360.0);

    REQUIRE(wrapped.direction_degrees() == Approx(10.0));
    REQUIRE(negative.direction_degrees() == Approx(350.0));
    REQUIRE(full_circle.direction_degrees() == Approx(0.0));
}

TEST_CASE("Wind reports cardinal direction", "[measurements]") {
    REQUIRE(Wind(1.0, 0.0).cardinal_direction() == "N");
    REQUIRE(Wind(1.0, 22.5).cardinal_direction() == "NNE");
    REQUIRE(Wind(1.0, 45.0).cardinal_direction() == "NE");
    REQUIRE(Wind(1.0, 90.0).cardinal_direction() == "E");
    REQUIRE(Wind(1.0, 180.0).cardinal_direction() == "S");
    REQUIRE(Wind(1.0, 270.0).cardinal_direction() == "W");
    REQUIRE(Wind(1.0, 359.0).cardinal_direction() == "N");
}

TEST_CASE("Temperature and wind exceptions derive from WeatherException", "[measurements]") {
    REQUIRE_THROWS_AS(Temperature(100.0), WeatherException);
    REQUIRE_THROWS_AS(Wind(200.0, 0.0), WeatherException);
}
