#include "catch.hpp"

#include "Constants.hpp"
#include "DateRange.hpp"
#include "Forecast.hpp"
#include "ForecastDay.hpp"
#include "ForecastModel.hpp"
#include "ForecastPoint.hpp"
#include "GeoLocation.hpp"
#include "SimulatedForecastProvider.hpp"
#include "WeatherExceptions.hpp"
#include "WeatherQuery.hpp"
#include "test_factories.hpp"

#include <string>

namespace {

GeoLocation minsk() {
    return make_location("Minsk", 53.9, 27.5667);
}

DateRange days(int count) {
    return DateRange(
        at_minutes(0),
        at_minutes(count * HOURS_PER_DAY * MINUTES_PER_HOUR));
}

}

TEST_CASE("Weather query describes its period", "[services][query]") {
    const WeatherQuery query(minsk(), days(3));

    REQUIRE(query.location().name() == "Minsk");
    REQUIRE(query.region() == "Minsk");
    REQUIRE(query.period().start() == at_minutes(0));
    REQUIRE(query.day_count() == 3);
    REQUIRE(query.describe() == "Minsk, 3 days");
}

TEST_CASE("Weather query rounds partial days up", "[services][query]") {
    const WeatherQuery query(
        minsk(), DateRange(at_minutes(0),
                           at_minutes(HOURS_PER_DAY * MINUTES_PER_HOUR + 60)));

    REQUIRE(query.day_count() == 2);
}

TEST_CASE("Weather query accepts an explicit region", "[services][query]") {
    const WeatherQuery query(minsk(), days(1), "Grodno");

    REQUIRE(query.region() == "Grodno");
}

TEST_CASE("Weather query rejects invalid periods", "[services][query]") {
    REQUIRE_THROWS_AS(
        WeatherQuery(minsk(), DateRange(at_minutes(0), at_minutes(0))),
        InvalidForecastException);
    REQUIRE_THROWS_AS(
        WeatherQuery(minsk(), days(MAX_FORECAST_DAYS + 1)),
        InvalidForecastException);
}

TEST_CASE("Simulated provider exposes its model", "[services][provider]") {
    const SimulatedForecastProvider provider;
    const WeatherQuery query(minsk(), days(7));

    REQUIRE(provider.name() == "simulated 1.0");
    REQUIRE(provider.model().name() == "simulated");
    REQUIRE(provider.model().max_horizon_days() == MAX_FORECAST_DAYS);
    REQUIRE(provider.supports(query));
}

TEST_CASE("Simulated provider rejects queries beyond its horizon",
          "[services][provider]") {
    const ForecastModel model("small", "0.1", 5.0, 3, 1.0);
    const SimulatedForecastProvider provider(model);
    const WeatherQuery query(minsk(), days(7));

    REQUIRE_FALSE(provider.supports(query));
    REQUIRE_THROWS_AS(provider.forecast_for(query), InvalidForecastException);
}

TEST_CASE("Simulated provider builds a deterministic forecast",
          "[services][provider]") {
    const SimulatedForecastProvider provider;
    const WeatherQuery query(minsk(), days(3));

    const Forecast forecast = provider.forecast_for(query);

    REQUIRE(forecast.location().name() == "Minsk");
    REQUIRE(forecast.model_name() == "simulated 1.0");
    REQUIRE(forecast.issued_at() == query.period().start());
    REQUIRE(forecast.day_count() == 3);
    REQUIRE(forecast.days()[0].point_count() == SIMULATED_POINTS_PER_DAY);
    REQUIRE(forecast.days()[1].point_count() == SIMULATED_POINTS_PER_DAY);
    REQUIRE(forecast.days()[2].point_count() == SIMULATED_POINTS_PER_DAY);
    REQUIRE_FALSE(forecast.days()[0].precipitation_expected());
    REQUIRE(forecast.days()[1].precipitation_expected());
    REQUIRE_FALSE(forecast.days()[2].precipitation_expected());

    for (const auto& day : forecast.days()) {
        for (const auto& point : day.points()) {
            const double celsius = point.temperature().celsius();
            REQUIRE(celsius > ABSOLUTE_ZERO_C);
            REQUIRE(celsius < MAX_TEMPERATURE_C);
            REQUIRE(point.temperature_interval().contains(celsius));
            REQUIRE(point.wind().speed_mps() >= SIMULATED_WIND_BASE_MPS);
        }
    }
}

TEST_CASE("Simulated provider handles a partial day", "[services][provider]") {
    const SimulatedForecastProvider provider;
    const WeatherQuery query(
        minsk(),
        DateRange(at_minutes(0),
                  at_minutes(SIMULATED_POINT_INTERVAL_HOURS * MINUTES_PER_HOUR)));

    const Forecast forecast = provider.forecast_for(query);

    REQUIRE(forecast.day_count() == 1);
    REQUIRE(forecast.days()[0].point_count() == 2);
}

TEST_CASE("Simulated provider uses the model error for intervals",
          "[services][provider]") {
    const ForecastModel model("small", "0.1", 5.0, 3, 1.0);
    const SimulatedForecastProvider provider(model);
    const WeatherQuery query(minsk(), days(2));

    const Forecast forecast = provider.forecast_for(query);

    REQUIRE(forecast.model_name() == "small 0.1");
    REQUIRE(forecast.days()[0].points()[0].temperature_interval().width() ==
            Approx(2.0));
}

TEST_CASE("Simulated provider is repeatable", "[services][provider]") {
    const SimulatedForecastProvider provider;
    const WeatherQuery query(minsk(), days(4));

    const Forecast first = provider.forecast_for(query);
    const Forecast second = provider.forecast_for(query);

    REQUIRE(first.describe() == second.describe());
    for (std::size_t index = 0; index < first.day_count(); ++index) {
        REQUIRE(first.days()[index].average_temperature() ==
                Approx(second.days()[index].average_temperature()));
    }
}
