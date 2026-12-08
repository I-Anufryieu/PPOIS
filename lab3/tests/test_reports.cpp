#include "catch.hpp"

#include "ClimateReport.hpp"
#include "Constants.hpp"
#include "DailyReport.hpp"
#include "DateRange.hpp"
#include "ForecastDay.hpp"
#include "ForecastPoint.hpp"
#include "GeoLocation.hpp"
#include "Precipitation.hpp"
#include "Report.hpp"
#include "Temperature.hpp"
#include "WeatherExceptions.hpp"
#include "WeeklyReport.hpp"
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

}

TEST_CASE("Daily report exposes its forecast day", "[reports]") {
    const ForecastDay day = make_day(0, {10.0, 20.0, 30.0});
    const DailyReport report("Daily Minsk", minsk(), day);

    REQUIRE(report.title() == "Daily Minsk");
    REQUIRE(report.location().name() == "Minsk");
    REQUIRE(report.period().start() == at_minutes(0));
    REQUIRE(report.period().end() ==
            at_minutes(HOURS_PER_DAY * MINUTES_PER_HOUR));
    REQUIRE(report.day().point_count() == 3);
    REQUIRE(report.min_temperature() == Approx(10.0));
    REQUIRE(report.max_temperature() == Approx(30.0));
    REQUIRE_FALSE(report.precipitation_expected());
    REQUIRE(report.summary() == "3 points, 10.0..30.0 C");
    REQUIRE(report.describe() == "Daily Minsk: 3 points, 10.0..30.0 C");
}

TEST_CASE("Daily report detects precipitation", "[reports]") {
    const DailyReport report("Daily Minsk", minsk(),
                             make_day(0, {10.0}, 2.0));

    REQUIRE(report.precipitation_expected());
}

TEST_CASE("Daily report handles an empty day", "[reports]") {
    const DailyReport report("Daily Minsk", minsk(), make_day(0, {}));

    REQUIRE(report.summary() == "0 points");
    REQUIRE_THROWS_AS(report.min_temperature(), ForecastUnavailableException);
    REQUIRE_THROWS_AS(report.max_temperature(), ForecastUnavailableException);
}

TEST_CASE("Report works through its base interface", "[reports]") {
    const DailyReport daily("Daily Minsk", minsk(),
                            make_day(0, {10.0, 20.0}));
    const Report& report = daily;

    REQUIRE(report.title() == "Daily Minsk");
    REQUIRE(report.location().name() == "Minsk");
    REQUIRE(report.summary() == "2 points, 10.0..20.0 C");
    REQUIRE(report.describe() == "Daily Minsk: 2 points, 10.0..20.0 C");
}

namespace {

class AuthorReport : public Report {
public:
    using Report::Report;

    std::string summary() const override { return "summary"; }
};

}

TEST_CASE("Report stores its author", "[reports]") {
    const AuthorReport report("Title", minsk(),
                              DateRange(at_minutes(0), at_minutes(60)), "Bob");

    REQUIRE(report.author() == "Bob");
    REQUIRE(report.describe() == "Title: summary (Bob)");
}

TEST_CASE("Report rejects an empty title", "[reports]") {
    REQUIRE_THROWS_AS(DailyReport("", minsk(), make_day(0, {10.0})),
                      InvalidReportException);
}

TEST_CASE("Weekly report aggregates days", "[reports]") {
    WeeklyReport report("Week", minsk(),
                        DateRange(at_minutes(0),
                                  at_minutes(DAYS_PER_WEEK * HOURS_PER_DAY *
                                             MINUTES_PER_HOUR)));

    const ForecastDay first = make_day(0, {10.0, 20.0});
    const ForecastDay second = make_day(HOURS_PER_DAY * MINUTES_PER_HOUR,
                                        {30.0, 40.0});
    const ForecastDay wet = make_day(2 * HOURS_PER_DAY * MINUTES_PER_HOUR,
                                     {5.0}, 4.0);

    REQUIRE(report.day_count() == 0);
    REQUIRE(report.add_day(first));
    REQUIRE(report.add_day(second));
    REQUIRE_FALSE(report.add_day(first));
    REQUIRE(report.add_day(wet));

    REQUIRE(report.day_count() == 3);
    REQUIRE(report.days().size() == 3);
    REQUIRE(report.point_count() == 5);
    REQUIRE(report.min_temperature() == Approx(5.0));
    REQUIRE(report.max_temperature() == Approx(40.0));
    REQUIRE(report.average_temperature() == Approx(21.0));
    REQUIRE(report.precipitation_days() == 1);
    REQUIRE(report.summary() == "3 days, 5.0..40.0 C, 1 wet days");
    REQUIRE(report.describe() == "Week: 3 days, 5.0..40.0 C, 1 wet days");
}

TEST_CASE("Weekly report handles missing data", "[reports]") {
    WeeklyReport empty("Week", minsk(),
                       DateRange(at_minutes(0),
                                 at_minutes(DAYS_PER_WEEK * HOURS_PER_DAY *
                                            MINUTES_PER_HOUR)));

    REQUIRE(empty.summary() == "0 days");
    REQUIRE_THROWS_AS(empty.min_temperature(), InvalidReportException);
    REQUIRE_THROWS_AS(empty.max_temperature(), InvalidReportException);
    REQUIRE_THROWS_AS(empty.average_temperature(), InvalidReportException);

    empty.add_day(make_day(0, {}));
    empty.add_day(make_day(HOURS_PER_DAY * MINUTES_PER_HOUR, {}));
    REQUIRE(empty.summary() == "2 days, no data");
}

TEST_CASE("Weekly report validates added days", "[reports]") {
    const DateRange period(at_minutes(0),
                           at_minutes(DAYS_PER_WEEK * HOURS_PER_DAY *
                                      MINUTES_PER_HOUR));
    WeeklyReport report("Week", minsk(), period);

    REQUIRE_THROWS_AS(
        report.add_day(make_day(8 * HOURS_PER_DAY * MINUTES_PER_HOUR, {1.0})),
        InvalidReportException);

    for (int index = 0; index < DAYS_PER_WEEK; ++index) {
        REQUIRE(report.add_day(make_day(
            index * HOURS_PER_DAY * MINUTES_PER_HOUR, {1.0})));
    }
    REQUIRE_THROWS_AS(
        report.add_day(make_day(DAYS_PER_WEEK * HOURS_PER_DAY * MINUTES_PER_HOUR,
                                {1.0})),
        InvalidReportException);
}

TEST_CASE("Climate report stores normals", "[reports]") {
    const ClimateReport report("Climate", minsk(),
                               DateRange(at_minutes(0), at_minutes(365 * 1440)),
                               5.0, 600.0);

    REQUIRE(report.normal_temperature_c() == Approx(5.0));
    REQUIRE(report.normal_precipitation_mm() == Approx(600.0));
    REQUIRE(report.summary() == "normal 5.0 C, 600.0 mm");
    REQUIRE(report.describe() == "Climate: normal 5.0 C, 600.0 mm");
}

TEST_CASE("Climate report compares observations with normals", "[reports]") {
    const ClimateReport report("Climate", minsk(),
                               DateRange(at_minutes(0), at_minutes(365 * 1440)),
                               5.0, 600.0);

    REQUIRE(report.temperature_deviation(Temperature(8.0)) == Approx(3.0));
    REQUIRE(report.classify(Temperature(8.0)) == "above normal");
    REQUIRE(report.classify(Temperature(2.0)) == "below normal");
    REQUIRE(report.classify(Temperature(5.5)) == "normal");
    REQUIRE(report.classify(Temperature(6.0)) == "normal");
    REQUIRE(report.classify(Temperature(3.9)) == "below normal");
    REQUIRE(report.classify(Temperature(6.1)) == "above normal");
}

TEST_CASE("Climate report rejects invalid normals", "[reports]") {
    const DateRange period(at_minutes(0), at_minutes(365 * 1440));
    const double nan = std::numeric_limits<double>::quiet_NaN();

    REQUIRE_THROWS_AS(ClimateReport("", minsk(), period, 5.0, 600.0),
                      InvalidReportException);
    REQUIRE_THROWS_AS(ClimateReport("Climate", minsk(), period, nan, 600.0),
                      InvalidReportException);
    REQUIRE_THROWS_AS(
        ClimateReport("Climate", minsk(), period, ABSOLUTE_ZERO_C - 1.0, 600.0),
        InvalidReportException);
    REQUIRE_THROWS_AS(
        ClimateReport("Climate", minsk(), period, MAX_TEMPERATURE_C + 1.0, 600.0),
        InvalidReportException);
    REQUIRE_THROWS_AS(ClimateReport("Climate", minsk(), period, 5.0, -1.0),
                      InvalidReportException);
    REQUIRE_THROWS_AS(ClimateReport("Climate", minsk(), period, 5.0, nan),
                      InvalidReportException);
    REQUIRE_THROWS_AS(
        ClimateReport("Climate", minsk(), period, 5.0,
                      MAX_CLIMATE_PRECIPITATION_MM + 1.0),
        InvalidReportException);
}

TEST_CASE("Report errors are weather exceptions", "[reports]") {
    REQUIRE_THROWS_AS(DailyReport("", minsk(), make_day(0, {10.0})),
                      WeatherException);
    REQUIRE_THROWS_AS(ClimateReport("Climate", minsk(),
                                    DateRange(at_minutes(0), at_minutes(10)),
                                    5.0, -1.0),
                      WeatherException);
}
