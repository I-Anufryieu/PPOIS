#include "catch.hpp"

#include "Enums.hpp"
#include "Humidity.hpp"
#include "Precipitation.hpp"
#include "Pressure.hpp"
#include "Temperature.hpp"
#include "WeatherExceptions.hpp"

#include <limits>

TEST_CASE("Humidity stores relative humidity", "[measurements]") {
    const Humidity humidity(45.0);

    REQUIRE(humidity.percent() == Approx(45.0));
    REQUIRE(humidity.is_comfortable());
    REQUIRE(humidity.classify() == "comfortable");
}

TEST_CASE("Humidity rejects invalid values", "[measurements]") {
    REQUIRE_THROWS_AS(Humidity(-1.0), InvalidMeasurementException);
    REQUIRE_THROWS_AS(Humidity(101.0), InvalidMeasurementException);
    REQUIRE_THROWS_AS(Humidity(std::numeric_limits<double>::quiet_NaN()),
                      InvalidMeasurementException);
}

TEST_CASE("Humidity calculates dew point and absolute humidity", "[measurements]") {
    const Humidity half(50.0);
    const Humidity dry(0.0);
    const Temperature room(20.0);

    REQUIRE(half.dew_point(room) == Approx(9.25).epsilon(0.02));
    REQUIRE(dry.dew_point(room) == Approx(-273.15));
    REQUIRE(half.absolute_humidity(room) == Approx(8.64).epsilon(0.02));
    REQUIRE_THROWS_AS(half.absolute_humidity(Temperature(-273.15)),
                      InvalidMeasurementException);
}

TEST_CASE("Humidity classifies dry, comfortable and humid air", "[measurements]") {
    REQUIRE(Humidity(20.0).classify() == "dry");
    REQUIRE(Humidity(45.0).classify() == "comfortable");
    REQUIRE(Humidity(70.0).classify() == "humid");
    REQUIRE_FALSE(Humidity(29.0).is_comfortable());
    REQUIRE(Humidity(30.0).is_comfortable());
    REQUIRE(Humidity(60.0).is_comfortable());
    REQUIRE_FALSE(Humidity(61.0).is_comfortable());
}

TEST_CASE("Pressure stores hectopascals and classifies values", "[measurements]") {
    REQUIRE(Pressure(1013.0).hectopascals() == Approx(1013.0));
    REQUIRE(Pressure(980.0).classify() == "storm");
    REQUIRE(Pressure(995.0).classify() == "low");
    REQUIRE(Pressure(1010.0).classify() == "normal");
    REQUIRE(Pressure(1030.0).classify() == "high");
    REQUIRE(Pressure(989.0).is_storm());
    REQUIRE(Pressure(990.0).is_storm());
    REQUIRE_FALSE(Pressure(991.0).is_storm());
}

TEST_CASE("Pressure rejects invalid values", "[measurements]") {
    REQUIRE_THROWS_AS(Pressure(799.0), InvalidMeasurementException);
    REQUIRE_THROWS_AS(Pressure(1101.0), InvalidMeasurementException);
    REQUIRE_THROWS_AS(Pressure(std::numeric_limits<double>::quiet_NaN()),
                      InvalidMeasurementException);
}

TEST_CASE("Pressure detects trends", "[measurements]") {
    const Pressure previous(1000.0);

    REQUIRE(Pressure(1002.0).trend(previous) == TrendDirection::Rising);
    REQUIRE(Pressure(998.0).trend(previous) == TrendDirection::Falling);
    REQUIRE(Pressure(1000.5).trend(previous) == TrendDirection::Stable);
    REQUIRE(to_string(TrendDirection::Rising) == "rising");
    REQUIRE(to_string(TrendDirection::Falling) == "falling");
    REQUIRE(to_string(TrendDirection::Stable) == "stable");
}

TEST_CASE("Pressure converts to sea level", "[measurements]") {
    const Pressure pressure(900.0);
    const Temperature temperature(15.0);

    REQUIRE(pressure.to_sea_level(0.0, temperature) == Approx(900.0));
    REQUIRE(pressure.to_sea_level(500.0, temperature) > pressure.hectopascals());
    REQUIRE_THROWS_AS(pressure.to_sea_level(-501.0, temperature),
                      InvalidMeasurementException);
    REQUIRE_THROWS_AS(pressure.to_sea_level(9001.0, temperature),
                      InvalidMeasurementException);
    REQUIRE_THROWS_AS(pressure.to_sea_level(0.0, Temperature(-273.15)),
                      InvalidMeasurementException);
}

TEST_CASE("Precipitation stores amount and type", "[measurements]") {
    const Precipitation rain(5.0, PrecipitationType::Rain);

    REQUIRE(rain.amount_mm() == Approx(5.0));
    REQUIRE(rain.type() == PrecipitationType::Rain);
    REQUIRE_FALSE(rain.is_snow());
    REQUIRE(Precipitation(2.0, PrecipitationType::Snow).is_snow());
}

TEST_CASE("Precipitation rejects invalid amounts", "[measurements]") {
    REQUIRE_THROWS_AS(Precipitation(-1.0, PrecipitationType::Rain),
                      InvalidMeasurementException);
    REQUIRE_THROWS_AS(Precipitation(501.0, PrecipitationType::Rain),
                      InvalidMeasurementException);
    REQUIRE_THROWS_AS(Precipitation(std::numeric_limits<double>::quiet_NaN(),
                                    PrecipitationType::Rain),
                      InvalidMeasurementException);
}

TEST_CASE("Precipitation classifies intensity", "[measurements]") {
    REQUIRE(Precipitation(0.0, PrecipitationType::None).intensity() == "none");
    REQUIRE(Precipitation(1.0, PrecipitationType::Rain).intensity() == "light");
    REQUIRE(Precipitation(5.0, PrecipitationType::Rain).intensity() == "moderate");
    REQUIRE(Precipitation(20.0, PrecipitationType::Rain).intensity() == "heavy");
    REQUIRE(Precipitation(60.0, PrecipitationType::Rain).intensity() == "extreme");
    REQUIRE(Precipitation(5.0, PrecipitationType::Rain).classify() == "rain moderate");
    REQUIRE(Precipitation(1.0, PrecipitationType::Snow).classify() == "snow light");
    REQUIRE(Precipitation(1.0, PrecipitationType::Sleet).classify() == "sleet light");
    REQUIRE(Precipitation(1.0, PrecipitationType::Hail).classify() == "hail light");
    REQUIRE(Precipitation(0.0, PrecipitationType::None).classify() == "none none");
}

TEST_CASE("Precipitation accumulates and merges observations", "[measurements]") {
    const Precipitation rain(1.0, PrecipitationType::Rain);
    const Precipitation more_rain(2.0, PrecipitationType::Rain);
    const Precipitation snow(2.0, PrecipitationType::Snow);
    const Precipitation none(0.0, PrecipitationType::None);

    const Precipitation accumulated_rain = rain.accumulate(more_rain);
    const Precipitation accumulated_snow = none.accumulate(snow);
    const Precipitation mixed = rain.accumulate(snow);

    REQUIRE(accumulated_rain.amount_mm() == Approx(3.0));
    REQUIRE(accumulated_rain.type() == PrecipitationType::Rain);
    REQUIRE(accumulated_snow.amount_mm() == Approx(2.0));
    REQUIRE(accumulated_snow.type() == PrecipitationType::Snow);
    REQUIRE(mixed.type() == PrecipitationType::Rain);

    REQUIRE(rain.merge(snow).type() == PrecipitationType::Snow);
    REQUIRE(snow.merge(rain).type() == PrecipitationType::Snow);
    REQUIRE(rain.merge(more_rain).type() == PrecipitationType::Rain);
    REQUIRE(rain.merge(Precipitation(1.0, PrecipitationType::Snow)).type() ==
            PrecipitationType::Rain);
    REQUIRE_THROWS_AS(Precipitation(300.0, PrecipitationType::Rain)
                          .accumulate(Precipitation(300.0, PrecipitationType::Rain)),
                      InvalidMeasurementException);
}

TEST_CASE("Air measurement exceptions derive from WeatherException", "[measurements]") {
    REQUIRE_THROWS_AS(Humidity(200.0), WeatherException);
    REQUIRE_THROWS_AS(Pressure(200.0), WeatherException);
    REQUIRE_THROWS_AS(Precipitation(501.0, PrecipitationType::Rain), WeatherException);
}
