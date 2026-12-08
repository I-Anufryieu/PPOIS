#include "catch.hpp"

#include "ConfidenceInterval.hpp"
#include "Constants.hpp"
#include "DateRange.hpp"
#include "Forecast.hpp"
#include "ForecastDay.hpp"
#include "ForecastPoint.hpp"
#include "Precipitation.hpp"
#include "Temperature.hpp"
#include "WeatherExceptions.hpp"
#include "Wind.hpp"
#include "test_factories.hpp"

#include <limits>

namespace {

ForecastPoint make_point(int minutes, double celsius, double precipitation_mm = 0.0,
                         PrecipitationType type = PrecipitationType::None) {
    return ForecastPoint(at_minutes(minutes), Temperature(celsius), Wind(5.0, 180.0),
                         Precipitation(precipitation_mm, type),
                         ConfidenceInterval(celsius - 2.0, celsius + 2.0, 0.9));
}

ForecastDay make_day(int start_minutes, int hours) {
    return ForecastDay(DateRange(at_minutes(start_minutes),
                                 at_minutes(start_minutes + hours * MINUTES_PER_HOUR)));
}

}

TEST_CASE("Confidence interval stores bounds and checks values", "[forecast]") {
    const ConfidenceInterval interval(20.0, 24.0, 0.9);

    REQUIRE(interval.lower() == Approx(20.0));
    REQUIRE(interval.upper() == Approx(24.0));
    REQUIRE(interval.confidence() == Approx(0.9));
    REQUIRE(interval.width() == Approx(4.0));
    REQUIRE(interval.midpoint() == Approx(22.0));
    REQUIRE(interval.contains(20.0));
    REQUIRE(interval.contains(22.0));
    REQUIRE(interval.contains(24.0));
    REQUIRE_FALSE(interval.contains(19.9));
    REQUIRE_FALSE(interval.contains(24.1));
    REQUIRE_FALSE(interval.contains(std::numeric_limits<double>::quiet_NaN()));
}

TEST_CASE("Confidence interval rejects invalid input", "[forecast]") {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double infinity = std::numeric_limits<double>::infinity();

    REQUIRE_THROWS_AS(ConfidenceInterval(24.0, 20.0, 0.9), InvalidForecastException);
    REQUIRE_THROWS_AS(ConfidenceInterval(nan, 20.0, 0.9), InvalidForecastException);
    REQUIRE_THROWS_AS(ConfidenceInterval(20.0, infinity, 0.9), InvalidForecastException);
    REQUIRE_THROWS_AS(ConfidenceInterval(20.0, 24.0, 0.0), InvalidForecastException);
    REQUIRE_THROWS_AS(ConfidenceInterval(20.0, 24.0, -0.1), InvalidForecastException);
    REQUIRE_THROWS_AS(ConfidenceInterval(20.0, 24.0, 1.1), InvalidForecastException);
    REQUIRE_THROWS_AS(ConfidenceInterval(20.0, 24.0, nan), InvalidForecastException);
    REQUIRE_NOTHROW(ConfidenceInterval(20.0, 24.0, 1.0));
}

TEST_CASE("Confidence interval narrows and describes itself", "[forecast]") {
    const ConfidenceInterval interval(20.0, 24.0, 0.9);
    const ConfidenceInterval narrowed = interval.narrow(0.5);

    REQUIRE(narrowed.lower() == Approx(21.0));
    REQUIRE(narrowed.upper() == Approx(23.0));
    REQUIRE(narrowed.confidence() == Approx(0.9));
    REQUIRE(interval.narrow(1.0).width() == Approx(4.0));
    REQUIRE(interval.describe() == "[20.0, 24.0] at 90%");

    REQUIRE_THROWS_AS(interval.narrow(0.0), InvalidForecastException);
    REQUIRE_THROWS_AS(interval.narrow(1.1), InvalidForecastException);
    REQUIRE_THROWS_AS(interval.narrow(std::numeric_limits<double>::quiet_NaN()),
                      InvalidForecastException);
}

TEST_CASE("Forecast point stores measurements and timing", "[forecast]") {
    const ForecastPoint point = make_point(180, 20.0);

    REQUIRE(point.valid_at() == at_minutes(180));
    REQUIRE(point.temperature().celsius() == Approx(20.0));
    REQUIRE(point.wind().speed_mps() == Approx(5.0));
    REQUIRE(point.precipitation().type() == PrecipitationType::None);
    REQUIRE(point.temperature_interval().confidence() == Approx(0.9));
    REQUIRE(point.is_valid_at(at_minutes(180)));
    REQUIRE(point.is_valid_at(at_minutes(90)));
    REQUIRE(point.is_valid_at(at_minutes(270)));
    REQUIRE_FALSE(point.is_valid_at(at_minutes(89)));
    REQUIRE_FALSE(point.is_valid_at(at_minutes(271)));
}

TEST_CASE("Forecast point computes feels-like and agreement", "[forecast]") {
    const ForecastPoint cold = make_point(0, 0.0);
    const ForecastPoint warm = make_point(0, 20.0);
    const ForecastPoint rainy = make_point(0, 10.0, 2.0, PrecipitationType::Rain);

    REQUIRE(cold.feels_like() < 0.0);
    REQUIRE(warm.feels_like() == Approx(20.0));
    REQUIRE(rainy.precipitation_expected());
    REQUIRE_FALSE(warm.precipitation_expected());
    REQUIRE(rainy.agrees_with(Temperature(11.0)));
    REQUIRE(rainy.agrees_with(Temperature(12.0), 2.0));
    REQUIRE_FALSE(rainy.agrees_with(Temperature(12.1), 2.0));
    REQUIRE_THROWS_AS(rainy.agrees_with(Temperature(10.0), -1.0),
                      InvalidForecastException);
    REQUIRE_THROWS_AS(
        rainy.agrees_with(Temperature(10.0), std::numeric_limits<double>::quiet_NaN()),
        InvalidForecastException);
}

TEST_CASE("Forecast point rejects an inconsistent interval", "[forecast]") {
    REQUIRE_THROWS_AS(
        ForecastPoint(at_minutes(0), Temperature(20.0), Wind(5.0, 180.0),
                      Precipitation(0.0, PrecipitationType::None),
                      ConfidenceInterval(0.0, 10.0, 0.9)),
        InvalidForecastException);
}

TEST_CASE("Forecast point describes conditions", "[forecast]") {
    REQUIRE(make_point(0, 20.0).describe() ==
            "20.0 C, wind 5.0 m/s, none, [18.0, 22.0] at 90%");
}

TEST_CASE("Forecast day accepts points inside its period", "[forecast]") {
    ForecastDay day = make_day(0, HOURS_PER_DAY);

    REQUIRE(day.point_count() == 0);
    REQUIRE(day.contains(at_minutes(0)));
    REQUIRE(day.contains(at_minutes(HOURS_PER_DAY * MINUTES_PER_HOUR)));
    REQUIRE_FALSE(day.contains(at_minutes(-1)));
    REQUIRE_FALSE(day.contains(at_minutes(HOURS_PER_DAY * MINUTES_PER_HOUR + 1)));

    REQUIRE(day.add_point(make_point(180, 10.0)));
    REQUIRE(day.add_point(make_point(360, 20.0)));
    REQUIRE(day.add_point(make_point(540, 30.0)));
    REQUIRE_FALSE(day.add_point(make_point(180, 15.0)));
    REQUIRE(day.point_count() == 3);
    REQUIRE(day.points().size() == 3);
    REQUIRE(day.point_at(at_minutes(180)).temperature().celsius() == Approx(10.0));
    REQUIRE(day.point_at(at_minutes(210)).temperature().celsius() == Approx(10.0));
    REQUIRE_THROWS_AS(day.point_at(at_minutes(0)), ForecastUnavailableException);
    REQUIRE_THROWS_AS(day.add_point(make_point(1441, 10.0)), InvalidForecastException);
}

TEST_CASE("Forecast day computes temperature statistics", "[forecast]") {
    ForecastDay day = make_day(0, HOURS_PER_DAY);
    day.add_point(make_point(180, 10.0));
    day.add_point(make_point(360, 20.0));
    day.add_point(make_point(540, 30.0));

    REQUIRE(day.min_temperature() == Approx(10.0));
    REQUIRE(day.max_temperature() == Approx(30.0));
    REQUIRE(day.average_temperature() == Approx(20.0));
    REQUIRE_FALSE(day.precipitation_expected());
    REQUIRE(day.describe() == "3 points, 10.0..30.0 C");

    ForecastDay wet = make_day(0, HOURS_PER_DAY);
    wet.add_point(make_point(180, 10.0, 2.0, PrecipitationType::Rain));
    REQUIRE(wet.precipitation_expected());
}

TEST_CASE("Forecast day rejects statistics without points", "[forecast]") {
    const ForecastDay day = make_day(0, HOURS_PER_DAY);

    REQUIRE_THROWS_AS(day.min_temperature(), ForecastUnavailableException);
    REQUIRE_THROWS_AS(day.max_temperature(), ForecastUnavailableException);
    REQUIRE_THROWS_AS(day.average_temperature(), ForecastUnavailableException);
    REQUIRE(day.describe() == "0 points");
}

TEST_CASE("Forecast stores days and answers queries", "[forecast]") {
    Forecast forecast(make_location("Minsk", 53.9, 27.5667), "GFS", at_minutes(0));

    REQUIRE(forecast.location().name() == "Minsk");
    REQUIRE(forecast.model_name() == "GFS");
    REQUIRE(forecast.issued_at() == at_minutes(0));
    REQUIRE(forecast.day_count() == 0);

    ForecastDay first = make_day(0, HOURS_PER_DAY);
    first.add_point(make_point(180, 10.0));
    first.add_point(make_point(360, 20.0));

    ForecastDay second = make_day(HOURS_PER_DAY * MINUTES_PER_HOUR, HOURS_PER_DAY);
    second.add_point(make_point(1620, 30.0));

    REQUIRE(forecast.add_day(first));
    REQUIRE(forecast.add_day(second));
    REQUIRE_FALSE(forecast.add_day(first));
    REQUIRE(forecast.day_count() == 2);
    REQUIRE(forecast.days().size() == 2);
    REQUIRE(forecast.day_at(at_minutes(180)).point_count() == 2);
    REQUIRE(forecast.temperature_at(at_minutes(180)) == Approx(10.0));
    REQUIRE(forecast.temperature_at(at_minutes(1620)) == Approx(30.0));
    REQUIRE(forecast.average_temperature() == Approx(20.0));
    REQUIRE(forecast.covers(DateRange(at_minutes(180), at_minutes(1620))));
    REQUIRE_FALSE(forecast.covers(DateRange(at_minutes(-1), at_minutes(180))));
    REQUIRE(forecast.describe() == "Minsk GFS: 2 days");
    REQUIRE_THROWS_AS(forecast.day_at(at_minutes(-1)), ForecastUnavailableException);
}

TEST_CASE("Forecast enforces its day limit", "[forecast]") {
    Forecast forecast(make_location("Minsk", 53.9, 27.5667), "GFS", at_minutes(0));

    for (int index = 0; index < MAX_FORECAST_DAYS; ++index) {
        const int start = index * HOURS_PER_DAY * MINUTES_PER_HOUR;
        REQUIRE(forecast.add_day(make_day(start, HOURS_PER_DAY)));
    }

    const int extra_start = MAX_FORECAST_DAYS * HOURS_PER_DAY * MINUTES_PER_HOUR;
    REQUIRE_THROWS_AS(forecast.add_day(make_day(extra_start, HOURS_PER_DAY)),
                      InvalidForecastException);
}

TEST_CASE("Forecast rejects an empty model and empty average", "[forecast]") {
    const GeoLocation location = make_location("Minsk", 53.9, 27.5667);

    REQUIRE_THROWS_AS(Forecast(location, "", at_minutes(0)), InvalidForecastException);

    const Forecast empty(location, "GFS", at_minutes(0));
    REQUIRE_THROWS_AS(empty.average_temperature(), ForecastUnavailableException);
}

TEST_CASE("Forecast exceptions derive from WeatherException", "[forecast]") {
    const GeoLocation location = make_location("Minsk", 53.9, 27.5667);
    const Forecast empty(location, "GFS", at_minutes(0));

    REQUIRE_THROWS_AS(ConfidenceInterval(24.0, 20.0, 0.9), WeatherException);
    REQUIRE_THROWS_AS(empty.day_at(at_minutes(0)), WeatherException);
}
