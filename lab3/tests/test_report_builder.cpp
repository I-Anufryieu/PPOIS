#include "catch.hpp"

#include "Constants.hpp"
#include "DateRange.hpp"
#include "Forecast.hpp"
#include "ForecastDay.hpp"
#include "ForecastPoint.hpp"
#include "GeoLocation.hpp"
#include "Precipitation.hpp"
#include "ReportBuilder.hpp"
#include "ReportStatistics.hpp"
#include "Temperature.hpp"
#include "WeatherExceptions.hpp"
#include "Wind.hpp"
#include "test_factories.hpp"

#include <cmath>
#include <limits>
#include <string>
#include <vector>

namespace {

GeoLocation minsk() {
    return make_location("Minsk", 53.9, 27.5667);
}

ForecastDay make_day(int start_minutes, const std::vector<double>& temperatures,
                     double precipitation_mm = 0.0) {
    ForecastDay day(DateRange(
        at_minutes(start_minutes),
        at_minutes(start_minutes + HOURS_PER_DAY * MINUTES_PER_HOUR)));
    int offset = 180;
    for (const double celsius : temperatures) {
        const PrecipitationType type = precipitation_mm > 0.0
                                           ? PrecipitationType::Rain
                                           : PrecipitationType::None;
        day.add_point(ForecastPoint(
            at_minutes(start_minutes + offset), Temperature(celsius),
            Wind(5.0, 180.0), Precipitation(precipitation_mm, type),
            ConfidenceInterval(celsius - 2.0, celsius + 2.0, 0.9)));
        offset += 180;
    }
    return day;
}

Forecast make_forecast(const std::vector<ForecastDay>& days) {
    Forecast forecast(minsk(), "test-model", at_minutes(0));
    for (const auto& day : days) {
        forecast.add_day(day);
    }
    return forecast;
}

}

TEST_CASE("Report statistics describes a sample", "[reports][statistics]") {
    const ReportStatistics statistics({10.0, 20.0, 30.0, 40.0, 50.0});

    REQUIRE(statistics.count() == 5);
    REQUIRE(statistics.minimum() == Approx(10.0));
    REQUIRE(statistics.maximum() == Approx(50.0));
    REQUIRE(statistics.average() == Approx(30.0));
    REQUIRE(statistics.median() == Approx(30.0));
    REQUIRE(statistics.standard_deviation() == Approx(std::sqrt(200.0)));
    REQUIRE(statistics.range() == Approx(40.0));
    REQUIRE(statistics.describe() ==
            "5 values, avg=30.0, min=10.0, max=50.0");
}

TEST_CASE("Report statistics sorts values and handles even counts",
          "[reports][statistics]") {
    const ReportStatistics statistics({4.0, 1.0, 3.0, 2.0});

    REQUIRE(statistics.count() == 4);
    REQUIRE(statistics.minimum() == Approx(1.0));
    REQUIRE(statistics.maximum() == Approx(4.0));
    REQUIRE(statistics.average() == Approx(2.5));
    REQUIRE(statistics.median() == Approx(2.5));
    REQUIRE(statistics.standard_deviation() == Approx(std::sqrt(1.25)));
    REQUIRE(statistics.range() == Approx(3.0));
    REQUIRE(statistics.describe() ==
            "4 values, avg=2.5, min=1.0, max=4.0");
    REQUIRE(statistics.values() == std::vector<double>{1.0, 2.0, 3.0, 4.0});
}

TEST_CASE("Report statistics handles a single value", "[reports][statistics]") {
    const ReportStatistics statistics({7.0});

    REQUIRE(statistics.count() == 1);
    REQUIRE(statistics.median() == Approx(7.0));
    REQUIRE(statistics.standard_deviation() == Approx(0.0));
    REQUIRE(statistics.range() == Approx(0.0));
    REQUIRE(statistics.describe() ==
            "1 values, avg=7.0, min=7.0, max=7.0");
}

TEST_CASE("Report statistics rejects empty and non-finite input",
          "[reports][statistics]") {
    const std::vector<double> empty;
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double inf = std::numeric_limits<double>::infinity();

    REQUIRE_THROWS_AS(ReportStatistics(empty), InvalidReportException);
    REQUIRE_THROWS_AS(ReportStatistics(std::vector<double>{1.0, nan}),
                      InvalidReportException);
    REQUIRE_THROWS_AS(ReportStatistics(std::vector<double>{inf, 1.0}),
                      InvalidReportException);
}

TEST_CASE("Report builder builds a daily report", "[reports][builder]") {
    const Forecast forecast = make_forecast({make_day(0, {10.0, 20.0, 30.0})});

    const DailyReport report =
        ReportBuilder::build_daily(forecast, at_minutes(180), "Daily Minsk");

    REQUIRE(report.title() == "Daily Minsk");
    REQUIRE(report.location().name() == "Minsk");
    REQUIRE(report.period().start() == at_minutes(0));
    REQUIRE(report.period().end() ==
            at_minutes(HOURS_PER_DAY * MINUTES_PER_HOUR));
    REQUIRE(report.day().point_count() == 3);
    REQUIRE(report.min_temperature() == Approx(10.0));
    REQUIRE(report.max_temperature() == Approx(30.0));
    REQUIRE(report.summary() == "3 points, 10.0..30.0 C");
    REQUIRE(report.describe() == "Daily Minsk: 3 points, 10.0..30.0 C");
}

TEST_CASE("Report builder rejects a day missing from the forecast",
          "[reports][builder]") {
    const Forecast forecast = make_forecast({make_day(0, {10.0})});

    REQUIRE_THROWS_AS(
        ReportBuilder::build_daily(forecast,
                                   at_minutes(5 * HOURS_PER_DAY * MINUTES_PER_HOUR),
                                   "Daily Minsk"),
        ForecastUnavailableException);
}

TEST_CASE("Report builder builds a weekly report", "[reports][builder]") {
    const Forecast forecast = make_forecast({
        make_day(0, {10.0, 20.0}),
        make_day(HOURS_PER_DAY * MINUTES_PER_HOUR, {30.0, 40.0}),
        make_day(2 * HOURS_PER_DAY * MINUTES_PER_HOUR, {5.0}, 4.0),
    });
    const DateRange period(
        at_minutes(0),
        at_minutes(3 * HOURS_PER_DAY * MINUTES_PER_HOUR));

    const WeeklyReport report =
        ReportBuilder::build_weekly(forecast, period, "Week");

    REQUIRE(report.title() == "Week");
    REQUIRE(report.day_count() == 3);
    REQUIRE(report.point_count() == 5);
    REQUIRE(report.min_temperature() == Approx(5.0));
    REQUIRE(report.max_temperature() == Approx(40.0));
    REQUIRE(report.average_temperature() == Approx(21.0));
    REQUIRE(report.precipitation_days() == 1);
    REQUIRE(report.summary() == "3 days, 5.0..40.0 C, 1 wet days");
}

TEST_CASE("Report builder rejects an empty weekly range", "[reports][builder]") {
    const Forecast forecast = make_forecast(
        {make_day(2 * HOURS_PER_DAY * MINUTES_PER_HOUR, {10.0})});
    const DateRange period(
        at_minutes(0),
        at_minutes(HOURS_PER_DAY * MINUTES_PER_HOUR));

    REQUIRE_THROWS_AS(ReportBuilder::build_weekly(forecast, period, "Week"),
                      InvalidReportException);
}

TEST_CASE("Report builder rejects a range longer than a week",
          "[reports][builder]") {
    std::vector<ForecastDay> days;
    for (int index = 0; index < DAYS_PER_WEEK + 1; ++index) {
        days.push_back(make_day(index * HOURS_PER_DAY * MINUTES_PER_HOUR,
                                {1.0}));
    }
    const Forecast forecast = make_forecast(days);
    const DateRange period(
        at_minutes(0),
        at_minutes((DAYS_PER_WEEK + 1) * HOURS_PER_DAY * MINUTES_PER_HOUR));

    REQUIRE_THROWS_AS(ReportBuilder::build_weekly(forecast, period, "Week"),
                      InvalidReportException);
}

TEST_CASE("Report builder builds a climate report", "[reports][builder]") {
    const DateRange period(at_minutes(0), at_minutes(365 * 1440));

    const ClimateReport report = ReportBuilder::build_climate(
        minsk(), period, {0.0, 10.0, 20.0}, {100.0, 200.0}, "Climate");

    REQUIRE(report.title() == "Climate");
    REQUIRE(report.location().name() == "Minsk");
    REQUIRE(report.normal_temperature_c() == Approx(10.0));
    REQUIRE(report.normal_precipitation_mm() == Approx(300.0));
    REQUIRE(report.temperature_deviation(Temperature(12.0)) == Approx(2.0));
    REQUIRE(report.classify(Temperature(12.0)) == "above normal");
    REQUIRE(report.summary() == "normal 10.0 C, 300.0 mm");
    REQUIRE(report.describe() == "Climate: normal 10.0 C, 300.0 mm");
}

TEST_CASE("Report builder treats missing precipitation as zero",
          "[reports][builder]") {
    const DateRange period(at_minutes(0), at_minutes(365 * 1440));
    const std::vector<double> no_precipitation;

    const ClimateReport report = ReportBuilder::build_climate(
        minsk(), period, {5.0}, no_precipitation, "Climate");

    REQUIRE(report.normal_temperature_c() == Approx(5.0));
    REQUIRE(report.normal_precipitation_mm() == Approx(0.0));
    REQUIRE(report.summary() == "normal 5.0 C, 0.0 mm");
}

TEST_CASE("Report builder rejects invalid climate data", "[reports][builder]") {
    const DateRange period(at_minutes(0), at_minutes(365 * 1440));
    const std::vector<double> empty;
    const double nan = std::numeric_limits<double>::quiet_NaN();

    REQUIRE_THROWS_AS(
        ReportBuilder::build_climate(minsk(), period, empty, {100.0},
                                     "Climate"),
        InvalidReportException);
    REQUIRE_THROWS_AS(
        ReportBuilder::build_climate(minsk(), period, {5.0}, {nan},
                                     "Climate"),
        InvalidReportException);
    REQUIRE_THROWS_AS(
        ReportBuilder::build_climate(minsk(), period, {5.0}, {-1.0},
                                     "Climate"),
        InvalidReportException);
}
