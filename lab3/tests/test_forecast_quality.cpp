#include "catch.hpp"

#include "Constants.hpp"
#include "DateRange.hpp"
#include "Enums.hpp"
#include "Forecast.hpp"
#include "ForecastAccuracy.hpp"
#include "ForecastComparison.hpp"
#include "ForecastDay.hpp"
#include "ForecastPoint.hpp"
#include "ForecastTrend.hpp"
#include "GeoLocation.hpp"
#include "Precipitation.hpp"
#include "SensorReading.hpp"
#include "Temperature.hpp"
#include "WeatherExceptions.hpp"
#include "Wind.hpp"
#include "test_factories.hpp"

#include <cmath>
#include <limits>
#include <string>
#include <utility>
#include <vector>

namespace {

ForecastPoint make_point(int minutes, double celsius) {
    return ForecastPoint(at_minutes(minutes), Temperature(celsius), Wind(5.0, 180.0),
                         Precipitation(0.0, PrecipitationType::None),
                         ConfidenceInterval(celsius - 2.0, celsius + 2.0, 0.9));
}

GeoLocation minsk() {
    return make_location("Minsk", 53.9, 27.5667);
}

Forecast make_forecast_at(
    const GeoLocation& location,
    const std::vector<std::pair<int, double>>& points,
    const std::string& model = "GFS") {
    Forecast forecast(location, model, at_minutes(0));
    ForecastDay day(
        DateRange(at_minutes(0), at_minutes(HOURS_PER_DAY * MINUTES_PER_HOUR)));
    for (const auto& entry : points) {
        day.add_point(make_point(entry.first, entry.second));
    }
    forecast.add_day(day);
    return forecast;
}

Forecast make_forecast(const std::vector<std::pair<int, double>>& points,
                       const std::string& model = "GFS") {
    return make_forecast_at(minsk(), points, model);
}

Forecast make_daily_forecast(const std::vector<double>& temperatures) {
    Forecast forecast(minsk(), "GFS", at_minutes(0));
    for (std::size_t index = 0; index < temperatures.size(); ++index) {
        const int start =
            static_cast<int>(index) * HOURS_PER_DAY * MINUTES_PER_HOUR;
        ForecastDay day(DateRange(
            at_minutes(start),
            at_minutes(start + HOURS_PER_DAY * MINUTES_PER_HOUR)));
        day.add_point(make_point(start + 180, temperatures[index]));
        forecast.add_day(day);
    }
    return forecast;
}

SensorReading reading(int minutes, double value,
                      SensorType type = SensorType::Temperature,
                      ReadingQuality quality = ReadingQuality::Good,
                      const std::string& unit = "C") {
    return SensorReading("temp-1", type, value, unit, at_minutes(minutes),
                         quality);
}

}

TEST_CASE("Forecast trend reports rising temperatures", "[forecast][quality]") {
    const Forecast forecast = make_daily_forecast({10.0, 20.0, 30.0});
    const ForecastTrend trend(forecast);

    REQUIRE(trend.direction() == TrendDirection::Rising);
    REQUIRE(trend.delta_c() == Approx(20.0));
    REQUIRE(trend.rate_per_day() == Approx(10.0));
    REQUIRE(trend.is_significant());
    REQUIRE(trend.sample_count() == 3);
    REQUIRE(trend.describe() == "rising 20.0 C over 3 days");
}

TEST_CASE("Forecast trend reports falling temperatures", "[forecast][quality]") {
    const Forecast forecast = make_daily_forecast({30.0, 20.0, 10.0});
    const ForecastTrend trend(forecast);

    REQUIRE(trend.direction() == TrendDirection::Falling);
    REQUIRE(trend.delta_c() == Approx(-20.0));
    REQUIRE(trend.rate_per_day() == Approx(-10.0));
    REQUIRE(trend.is_significant());
    REQUIRE(trend.describe() == "falling 20.0 C over 3 days");
}

TEST_CASE("Forecast trend reports a stable change", "[forecast][quality]") {
    const Forecast forecast = make_daily_forecast({20.0, 20.5});
    const ForecastTrend trend(forecast);

    REQUIRE(trend.direction() == TrendDirection::Stable);
    REQUIRE(trend.delta_c() == Approx(0.5));
    REQUIRE(trend.rate_per_day() == Approx(0.5));
    REQUIRE_FALSE(trend.is_significant());
    REQUIRE(trend.sample_count() == 2);
    REQUIRE(trend.describe() == "stable 0.5 C over 2 days");
}

TEST_CASE("Forecast trend needs two populated days", "[forecast][quality]") {
    Forecast forecast(minsk(), "GFS", at_minutes(0));
    forecast.add_day(ForecastDay(
        DateRange(at_minutes(0), at_minutes(HOURS_PER_DAY * MINUTES_PER_HOUR))));
    REQUIRE_THROWS_AS(ForecastTrend(forecast), ForecastUnavailableException);

    ForecastDay second(DateRange(
        at_minutes(HOURS_PER_DAY * MINUTES_PER_HOUR),
        at_minutes(2 * HOURS_PER_DAY * MINUTES_PER_HOUR)));
    second.add_point(make_point(1620, 10.0));
    forecast.add_day(second);
    REQUIRE_THROWS_AS(ForecastTrend(forecast), ForecastUnavailableException);

    ForecastDay third(DateRange(
        at_minutes(2 * HOURS_PER_DAY * MINUTES_PER_HOUR),
        at_minutes(3 * HOURS_PER_DAY * MINUTES_PER_HOUR)));
    third.add_point(make_point(3060, 20.0));
    forecast.add_day(third);

    const ForecastTrend trend(forecast);
    REQUIRE(trend.sample_count() == 2);
    REQUIRE(trend.direction() == TrendDirection::Rising);
    REQUIRE(trend.delta_c() == Approx(10.0));
}

TEST_CASE("Forecast accuracy computes errors from observations",
          "[forecast][quality]") {
    const Forecast forecast =
        make_forecast({{180, 10.0}, {360, 20.0}, {540, 30.0}});
    const ForecastAccuracy accuracy(
        forecast, {reading(180, 12.0), reading(360, 18.0), reading(540, 33.0)});

    REQUIRE(accuracy.sample_count() == 3);
    REQUIRE(accuracy.mean_absolute_error() == Approx(7.0 / 3.0));
    REQUIRE(accuracy.bias() == Approx(-1.0));
    REQUIRE(accuracy.within_tolerance_ratio() == Approx(2.0 / 3.0));
    REQUIRE(accuracy.within_tolerance_ratio(1.0) == Approx(0.0));
    REQUIRE(accuracy.score() == Approx(100.0 - (7.0 / 3.0) * 10.0));
    REQUIRE(accuracy.grade() == "good");
    REQUIRE(accuracy.describe() ==
            "3 samples, MAE 2.3 C, bias -1.0 C, good");
}

TEST_CASE("Forecast accuracy recognises a perfect forecast",
          "[forecast][quality]") {
    const Forecast forecast = make_forecast({{180, 10.0}, {360, 20.0}});
    const ForecastAccuracy accuracy(forecast,
                                    {reading(180, 10.0), reading(360, 20.0)});

    REQUIRE(accuracy.mean_absolute_error() == Approx(0.0));
    REQUIRE(accuracy.bias() == Approx(0.0));
    REQUIRE(accuracy.within_tolerance_ratio() == Approx(1.0));
    REQUIRE(accuracy.score() == Approx(100.0));
    REQUIRE(accuracy.grade() == "excellent");
    REQUIRE(accuracy.describe() ==
            "2 samples, MAE 0.0 C, bias 0.0 C, excellent");
}

TEST_CASE("Forecast accuracy grades fair and poor forecasts",
          "[forecast][quality]") {
    const Forecast forecast = make_forecast({{180, 10.0}});

    const ForecastAccuracy fair(forecast, {reading(180, 14.0)});
    REQUIRE(fair.mean_absolute_error() == Approx(4.0));
    REQUIRE(fair.grade() == "fair");
    REQUIRE(fair.score() == Approx(60.0));

    const ForecastAccuracy poor(forecast, {reading(180, 16.5)});
    REQUIRE(poor.mean_absolute_error() == Approx(6.5));
    REQUIRE(poor.grade() == "poor");

    const ForecastAccuracy hopeless(forecast, {reading(180, 40.0)});
    REQUIRE(hopeless.mean_absolute_error() == Approx(30.0));
    REQUIRE(hopeless.score() == Approx(0.0));
}

TEST_CASE("Forecast accuracy filters observations and converts units",
          "[forecast][quality]") {
    const Forecast forecast = make_forecast({{180, 10.0}, {360, 20.0}});
    const ForecastAccuracy accuracy(
        forecast, {reading(180, 10.0), reading(180, 99.0, SensorType::Humidity),
                   reading(180, 50.0, SensorType::Temperature,
                           ReadingQuality::Bad),
                   reading(5000, 10.0),
                   reading(360, 68.0, SensorType::Temperature,
                           ReadingQuality::Good, "F")});

    REQUIRE(accuracy.sample_count() == 2);
    REQUIRE(accuracy.mean_absolute_error() == Approx(0.0));
    REQUIRE(accuracy.within_tolerance_ratio() == Approx(1.0));
}

TEST_CASE("Forecast accuracy rejects an empty sample", "[forecast][quality]") {
    const Forecast forecast = make_forecast({{180, 10.0}});

    REQUIRE_THROWS_AS(ForecastAccuracy(forecast, {}),
                      ForecastUnavailableException);
    REQUIRE_THROWS_AS(
        ForecastAccuracy(forecast,
                         {reading(180, 10.0, SensorType::Humidity)}),
        ForecastUnavailableException);
}

TEST_CASE("Forecast accuracy validates tolerance and units",
          "[forecast][quality]") {
    const Forecast forecast = make_forecast({{180, 10.0}});
    const ForecastAccuracy accuracy(forecast, {reading(180, 10.0)});

    REQUIRE_THROWS_AS(accuracy.within_tolerance_ratio(-0.1),
                      InvalidForecastException);
    REQUIRE_THROWS_AS(
        accuracy.within_tolerance_ratio(std::numeric_limits<double>::quiet_NaN()),
        InvalidForecastException);
    REQUIRE_THROWS_AS(
        ForecastAccuracy(
            forecast,
            {reading(180, 283.15, SensorType::Temperature, ReadingQuality::Good,
                     "K")}),
        InvalidMeasurementException);
}

TEST_CASE("Forecast comparison measures disagreement", "[forecast][quality]") {
    const Forecast first = make_forecast({{180, 10.0}, {360, 20.0}, {540, 30.0}});
    const Forecast second =
        make_forecast({{180, 12.0}, {360, 18.0}, {540, 33.0}}, "ECMWF");
    const ForecastComparison comparison(first, second);

    REQUIRE(comparison.shared_point_count() == 3);
    REQUIRE(comparison.average_difference() == Approx(-1.0));
    REQUIRE(comparison.mean_absolute_difference() == Approx(7.0 / 3.0));
    REQUIRE(comparison.max_difference() == Approx(3.0));
    REQUIRE(comparison.agreement_ratio() == Approx(2.0 / 3.0));
    REQUIRE(comparison.agreement_ratio(3.0) == Approx(1.0));
    REQUIRE(comparison.describe() ==
            "3 shared points, mean diff -1.0 C, max diff 3.0 C, agreement 67%");
}

TEST_CASE("Forecast comparison accepts identical forecasts",
          "[forecast][quality]") {
    const Forecast forecast = make_forecast({{180, 10.0}, {360, 20.0}});
    const ForecastComparison comparison(forecast, forecast);

    REQUIRE(comparison.shared_point_count() == 2);
    REQUIRE(comparison.average_difference() == Approx(0.0));
    REQUIRE(comparison.mean_absolute_difference() == Approx(0.0));
    REQUIRE(comparison.max_difference() == Approx(0.0));
    REQUIRE(comparison.agreement_ratio() == Approx(1.0));
    REQUIRE(comparison.describe() ==
            "2 shared points, mean diff 0.0 C, max diff 0.0 C, agreement 100%");
}

TEST_CASE("Forecast comparison skips points without a match",
          "[forecast][quality]") {
    const Forecast first = make_forecast({{180, 10.0}, {360, 20.0}, {540, 30.0}});
    const Forecast second = make_forecast({{180, 10.0}, {540, 28.0}});
    const ForecastComparison comparison(first, second);

    REQUIRE(comparison.shared_point_count() == 2);
    REQUIRE(comparison.mean_absolute_difference() == Approx(1.0));
}

TEST_CASE("Forecast comparison rejects incompatible forecasts",
          "[forecast][quality]") {
    const Forecast first = make_forecast({{180, 10.0}});
    const Forecast distant =
        make_forecast_at(make_location("Moscow", 55.75, 37.61), {{180, 10.0}});
    const Forecast no_overlap = make_forecast({{900, 10.0}});

    REQUIRE_THROWS_AS(ForecastComparison(first, distant),
                      InvalidForecastException);
    REQUIRE_THROWS_AS(ForecastComparison(first, no_overlap),
                      ForecastUnavailableException);

    const ForecastComparison comparison(first, first);
    REQUIRE_THROWS_AS(comparison.agreement_ratio(-1.0),
                      InvalidForecastException);
    REQUIRE_THROWS_AS(
        comparison.agreement_ratio(std::numeric_limits<double>::quiet_NaN()),
        InvalidForecastException);
}

TEST_CASE("Forecast quality errors are weather exceptions",
          "[forecast][quality]") {
    REQUIRE_THROWS_AS(ForecastTrend(make_forecast({{180, 10.0}})),
                      WeatherException);
    REQUIRE_THROWS_AS(ForecastAccuracy(make_forecast({{180, 10.0}}), {}),
                      WeatherException);
    REQUIRE_THROWS_AS(
        ForecastComparison(make_forecast({{180, 10.0}}),
                           make_forecast({{900, 10.0}})),
        WeatherException);
}
