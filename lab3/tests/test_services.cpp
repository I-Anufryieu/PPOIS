#include "catch.hpp"

#include "Alert.hpp"
#include "AlertChannel.hpp"
#include "AlertLevel.hpp"
#include "AlertRule.hpp"
#include "AlertService.hpp"
#include "Constants.hpp"
#include "DateRange.hpp"
#include "Enums.hpp"
#include "Forecast.hpp"
#include "ForecastDay.hpp"
#include "ForecastModel.hpp"
#include "ForecastPoint.hpp"
#include "ForecastService.hpp"
#include "GeoLocation.hpp"
#include "SensorReading.hpp"
#include "SimulatedForecastProvider.hpp"
#include "StationNetwork.hpp"
#include "StationService.hpp"
#include "Subscriber.hpp"
#include "SubscriptionService.hpp"
#include "User.hpp"
#include "WeatherExceptions.hpp"
#include "WeatherFacade.hpp"
#include "WeatherQuery.hpp"
#include "WeatherStation.hpp"
#include "test_factories.hpp"

#include <memory>
#include <string>
#include <vector>

namespace {

GeoLocation minsk() {
    return make_location("Minsk", 53.9, 27.5667);
}

DateRange days(int count) {
    return DateRange(
        at_minutes(0),
        at_minutes(count * HOURS_PER_DAY * MINUTES_PER_HOUR));
}

User make_user(const std::string& id) {
    return User(id, "User " + id, id + "@example.com");
}

Subscriber make_subscriber(const std::string& id, const std::string& region,
                           AlertSeverity severity) {
    Subscriber subscriber(make_user(id), region,
                          AlertLevel(severity, "level"));
    subscriber.add_channel(
        AlertChannel(ChannelType::Email, id + "@example.com"));
    return subscriber;
}

Alert make_alert(const std::string& id, AlertSeverity severity,
                 const std::string& region) {
    return Alert(id, AlertLevel(severity, "level"), region, "Title",
                 "Message", at_minutes(0), at_minutes(60));
}

AlertRule heat_rule(const std::string& region = "Minsk") {
    return AlertRule("heat", "Heat alert",
                     AlertLevel(AlertSeverity::Warning, "Warning"),
                     SensorType::Temperature,
                     ComparisonOperator::GreaterThan, 30.0, region);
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

TEST_CASE("Station service exposes its network", "[services][station]") {
    const StationService service;

    REQUIRE(service.station_count() == 0);
    REQUIRE(service.network().name() == "stations");
    REQUIRE(service.summary() == "stations: 0 stations, 0 active");
}

TEST_CASE("Station service registers and removes stations",
          "[services][station]") {
    StationService service(StationNetwork("test"));
    const WeatherStation station =
        make_station("st-1", "Minsk Main", 53.9, 27.5667);

    REQUIRE(service.station_count() == 0);
    REQUIRE(service.active_count() == 0);

    service.register_station(station);

    REQUIRE(service.station_count() == 1);
    REQUIRE(service.active_count() == 1);
    REQUIRE(service.find("st-1") != nullptr);
    REQUIRE(service.find("st-1")->name() == "Minsk Main");
    REQUIRE(service.summary() == "test: 1 stations, 1 active");
    REQUIRE_THROWS_AS(service.register_station(station),
                      DuplicateStationException);

    REQUIRE(service.remove_station("st-1"));
    REQUIRE_FALSE(service.remove_station("st-1"));
    REQUIRE(service.find("st-1") == nullptr);
}

TEST_CASE("Station service finds nearest and nearby stations",
          "[services][station]") {
    StationService service(StationNetwork("test"));
    service.register_station(
        make_station("st-1", "Minsk Main", 53.9, 27.5667));
    service.register_station(
        make_station("st-2", "Minsk North", 53.95, 27.6));

    const Coordinates point = minsk().coordinates();
    const auto nearest = service.nearest(point);
    REQUIRE(nearest != nullptr);
    REQUIRE(nearest->id() == "st-1");
    REQUIRE(service.within(point, 10.0).size() == 2);
    REQUIRE(service.within(point, 1.0).size() == 1);
}

TEST_CASE("Station service ignores inactive stations",
          "[services][station]") {
    WeatherStation inactive =
        make_station("st-2", "Minsk North", 53.95, 27.6);
    inactive.set_status(StationStatus::Maintenance);

    StationService service(StationNetwork("test"));
    service.register_station(
        make_station("st-1", "Minsk Main", 53.9, 27.5667));
    service.register_station(inactive);

    const Coordinates point = minsk().coordinates();
    REQUIRE(service.station_count() == 2);
    REQUIRE(service.active_count() == 1);
    REQUIRE(service.within(point, 10.0).size() == 1);
    REQUIRE(service.latest_readings(SensorType::Temperature).empty());
}

TEST_CASE("Station service aggregates readings", "[services][station]") {
    WeatherStation station =
        make_station("st-1", "Minsk Main", 53.9, 27.5667);
    station.add_sensor(make_temperature_sensor());
    station.record("temp-1", 10.0, at_minutes(0));
    station.record("temp-1", 20.0, at_minutes(30));

    StationService service(StationNetwork("test"));
    service.register_station(station);

    REQUIRE(service.latest_reading("st-1", SensorType::Temperature).value() ==
            Approx(20.0));
    REQUIRE(service.average_reading("st-1", SensorType::Temperature) ==
            Approx(15.0));

    const auto latest = service.latest_readings(SensorType::Temperature);
    REQUIRE(latest.size() == 1);
    REQUIRE(latest[0].value() == Approx(20.0));
    REQUIRE(service.network_average(SensorType::Temperature) == Approx(20.0));
}

TEST_CASE("Station service rejects missing stations and data",
          "[services][station]") {
    StationService service(StationNetwork("test"));

    REQUIRE_THROWS_AS(
        service.latest_reading("missing", SensorType::Temperature),
        InvalidStationException);
    REQUIRE_THROWS_AS(
        service.average_reading("missing", SensorType::Temperature),
        InvalidStationException);
    REQUIRE_THROWS_AS(service.network_average(SensorType::Temperature),
                      SensorUnavailableException);

    service.register_station(
        make_station("st-2", "Empty Station", 53.9, 27.5667));

    REQUIRE_THROWS_AS(
        service.latest_reading("st-2", SensorType::Temperature),
        SensorUnavailableException);
    REQUIRE(service.latest_readings(SensorType::Temperature).empty());
    REQUIRE_THROWS_AS(service.network_average(SensorType::Temperature),
                      SensorUnavailableException);
}

TEST_CASE("Forecast service uses the simulated provider by default",
          "[services][forecast]") {
    const ForecastService service;
    const WeatherQuery query(minsk(), days(2));

    REQUIRE(service.provider_name() == "simulated 1.0");
    REQUIRE(service.provider() != nullptr);
    REQUIRE(service.provider()->name() == "simulated 1.0");
    REQUIRE(service.supports(query));

    const Forecast forecast = service.forecast_for(query);
    REQUIRE(forecast.location().name() == "Minsk");
    REQUIRE(forecast.model_name() == "simulated 1.0");
    REQUIRE(forecast.day_count() == 2);
}

TEST_CASE("Forecast service accepts a custom provider",
          "[services][forecast]") {
    const auto provider = std::make_shared<SimulatedForecastProvider>(
        ForecastModel("small", "0.1", 5.0, 3, 1.0));
    const ForecastService service(provider);
    const WeatherQuery query(minsk(), days(7));

    REQUIRE(service.provider_name() == "small 0.1");
    REQUIRE_FALSE(service.supports(query));
    REQUIRE_THROWS_AS(service.forecast_for(query), InvalidForecastException);
}

TEST_CASE("Forecast service rejects a missing provider",
          "[services][forecast]") {
    REQUIRE_THROWS_AS(
        ForecastService(std::shared_ptr<const ForecastProvider>()),
        InvalidForecastException);
}

TEST_CASE("Forecast service builds daily and weekly reports",
          "[services][forecast]") {
    const ForecastService service;
    const WeatherQuery query(minsk(), days(3));

    const DailyReport daily =
        service.daily_report(query, at_minutes(180), "Daily");
    REQUIRE(daily.title() == "Daily");
    REQUIRE(daily.day().point_count() == SIMULATED_POINTS_PER_DAY);

    const WeeklyReport weekly = service.weekly_report(query, days(3), "Week");
    REQUIRE(weekly.title() == "Week");
    REQUIRE(weekly.day_count() == 3);
    REQUIRE(weekly.point_count() ==
            3 * static_cast<std::size_t>(SIMULATED_POINTS_PER_DAY));
}

TEST_CASE("Forecast service rejects reports outside the forecast",
          "[services][forecast]") {
    const ForecastService service;
    const WeatherQuery query(minsk(), days(1));
    const DateRange outside(
        at_minutes(5 * HOURS_PER_DAY * MINUTES_PER_HOUR),
        at_minutes(6 * HOURS_PER_DAY * MINUTES_PER_HOUR));

    REQUIRE_THROWS_AS(service.weekly_report(query, outside, "Week"),
                      InvalidReportException);
}

TEST_CASE("Alert service manages rules", "[services][alert]") {
    AlertService service;
    const AlertRule rule = heat_rule();

    REQUIRE(service.rule_count() == 0);
    REQUIRE(service.add_rule(rule));
    REQUIRE_FALSE(service.add_rule(rule));
    REQUIRE(service.rule_count() == 1);
    REQUIRE(service.find_rule("heat") != nullptr);
    REQUIRE(service.find_rule("heat")->threshold() == Approx(30.0));
    REQUIRE(service.engine().rule_count() == 1);

    REQUIRE(service.remove_rule("heat"));
    REQUIRE_FALSE(service.remove_rule("heat"));
    REQUIRE(service.find_rule("heat") == nullptr);
}

TEST_CASE("Alert service evaluates readings into history", "[services][alert]") {
    AlertService service;
    service.add_rule(heat_rule());
    const SensorReading reading("temp-1", SensorType::Temperature, 35.0, "C",
                                at_minutes(0));

    const std::vector<Alert> alerts =
        service.evaluate(reading, "Minsk", at_minutes(0));

    REQUIRE(alerts.size() == 1);
    REQUIRE(alerts[0].id() == "heat-1");
    REQUIRE(alerts[0].level().severity() == AlertSeverity::Warning);
    REQUIRE(alerts[0].region() == "Minsk");
    REQUIRE(alerts[0].source_rule_id() == "heat");
    REQUIRE(alerts[0].message().find("35.0") != std::string::npos);
    REQUIRE(service.history_size() == 1);
    REQUIRE(service.history().size() == 1);
    REQUIRE(service.history().alerts()[0].id() == "heat-1");
    REQUIRE(service.active_alerts(at_minutes(10)).size() == 1);
    REQUIRE(service.active_alerts(at_minutes(200)).empty());
    REQUIRE(service.purge_expired(at_minutes(200)) == 1);
    REQUIRE(service.history_size() == 0);
}

TEST_CASE("Alert service ignores non-matching rules", "[services][alert]") {
    const SensorReading hot("temp-1", SensorType::Temperature, 35.0, "C",
                            at_minutes(0));
    const SensorReading cool("temp-1", SensorType::Temperature, 20.0, "C",
                             at_minutes(0));

    AlertRule disabled = heat_rule();
    disabled.disable();
    AlertService disabled_service;
    disabled_service.add_rule(disabled);
    REQUIRE(disabled_service.evaluate(hot, "Minsk", at_minutes(0)).empty());

    AlertService regional_service;
    regional_service.add_rule(heat_rule("Grodno"));
    REQUIRE(regional_service.evaluate(hot, "Minsk", at_minutes(0)).empty());
    REQUIRE(regional_service.evaluate(hot, "Grodno", at_minutes(0)).size() ==
            1);

    AlertService service;
    service.add_rule(heat_rule());
    REQUIRE(service.evaluate(cool, "Minsk", at_minutes(0)).empty());
}

TEST_CASE("Alert service rejects invalid alert duration", "[services][alert]") {
    AlertService service;
    service.add_rule(heat_rule());
    const SensorReading reading("temp-1", SensorType::Temperature, 35.0, "C",
                                at_minutes(0));

    REQUIRE_THROWS_AS(service.evaluate(reading, "Minsk", at_minutes(0), 0),
                      InvalidAlertException);
}

TEST_CASE("Subscription service manages subscribers", "[services][subscription]") {
    SubscriptionService service;
    const Subscriber subscriber =
        make_subscriber("u-1", "Minsk", AlertSeverity::Advisory);

    REQUIRE(service.subscriber_count() == 0);
    REQUIRE(service.add_subscriber(subscriber));
    REQUIRE_FALSE(service.add_subscriber(subscriber));
    REQUIRE(service.subscriber_count() == 1);
    REQUIRE(service.subscribers().size() == 1);
    REQUIRE(service.find("u-1") != nullptr);
    REQUIRE(service.find("u-1")->region() == "Minsk");

    REQUIRE(service.remove_subscriber("u-1"));
    REQUIRE_FALSE(service.remove_subscriber("u-1"));
    REQUIRE(service.find("u-1") == nullptr);
}

TEST_CASE("Subscription service matches subscribers to alerts",
          "[services][subscription]") {
    SubscriptionService service;
    service.add_subscriber(
        make_subscriber("minsk", "Minsk", AlertSeverity::Advisory));
    service.add_subscriber(
        make_subscriber("grodno", "Grodno", AlertSeverity::Advisory));
    service.add_subscriber(
        make_subscriber("strict", "Minsk", AlertSeverity::Emergency));
    service.add_subscriber(
        make_subscriber("global", "", AlertSeverity::Info));

    Subscriber silent(make_user("silent"), "Minsk",
                      AlertLevel(AlertSeverity::Info, "level"));
    service.add_subscriber(silent);

    const Alert alert = make_alert("a-1", AlertSeverity::Warning, "Minsk");
    const std::vector<const Subscriber*> matched = service.matching(alert);

    REQUIRE(matched.size() == 2);
    REQUIRE(matched[0]->user().id() == "minsk");
    REQUIRE(matched[1]->user().id() == "global");
}

TEST_CASE("Subscription service broadcasts alerts", "[services][subscription]") {
    SubscriptionService service;
    service.add_subscriber(
        make_subscriber("minsk", "Minsk", AlertSeverity::Advisory));
    service.add_subscriber(
        make_subscriber("global", "", AlertSeverity::Info));
    service.add_subscriber(
        make_subscriber("grodno", "Grodno", AlertSeverity::Advisory));

    const Alert warning = make_alert("a-1", AlertSeverity::Warning, "Minsk");
    REQUIRE(service.broadcast(warning, at_minutes(0)) == 2);
    REQUIRE(service.delivered_count() == 2);
    REQUIRE(service.failed_count() == 0);
    REQUIRE(service.notifications().size() == 2);

    const Alert emergency =
        make_alert("a-2", AlertSeverity::Emergency, "Minsk");
    REQUIRE(service.broadcast(std::vector<Alert>{warning, emergency},
                              at_minutes(0)) == 4);
    REQUIRE(service.notifications().size() == 6);

    service.clear_notifications();
    REQUIRE(service.notifications().empty());
    REQUIRE(service.delivered_count() == 0);
}

TEST_CASE("Weather facade exposes its services", "[services][facade]") {
    WeatherFacade facade;

    REQUIRE(facade.stations().station_count() == 0);
    REQUIRE(facade.forecasts().provider_name() == "simulated 1.0");
    REQUIRE(facade.alerts().rule_count() == 0);
    REQUIRE(facade.subscriptions().subscriber_count() == 0);
}

TEST_CASE("Weather facade builds forecasts and reports", "[services][facade]") {
    const WeatherFacade facade;

    const WeatherQuery query = facade.query(minsk(), days(3), "Grodno");
    REQUIRE(query.region() == "Grodno");
    REQUIRE(query.day_count() == 3);
    REQUIRE(facade.stations().station_count() == 0);
    REQUIRE(facade.alerts().rule_count() == 0);
    REQUIRE(facade.subscriptions().subscriber_count() == 0);

    const Forecast forecast = facade.forecast_for(minsk(), days(3));
    REQUIRE(forecast.location().name() == "Minsk");
    REQUIRE(forecast.day_count() == 3);

    const DailyReport daily =
        facade.daily_report(minsk(), at_minutes(0), "Daily");
    REQUIRE(daily.title() == "Daily");
    REQUIRE(daily.period().start() == at_minutes(0));
    REQUIRE(daily.day().point_count() == SIMULATED_POINTS_PER_DAY);

    const WeeklyReport weekly =
        facade.weekly_report(minsk(), days(3), "Week");
    REQUIRE(weekly.day_count() == 3);
    REQUIRE(weekly.point_count() ==
            3 * static_cast<std::size_t>(SIMULATED_POINTS_PER_DAY));
}

TEST_CASE("Weather facade evaluates and publishes readings",
          "[services][facade]") {
    WeatherFacade facade;
    facade.alerts().add_rule(heat_rule());
    facade.subscriptions().add_subscriber(
        make_subscriber("u-1", "Minsk", AlertSeverity::Advisory));

    const SensorReading reading("temp-1", SensorType::Temperature, 35.0, "C",
                                at_minutes(0));

    REQUIRE(facade.evaluate(reading, "Minsk", at_minutes(0)).size() == 1);
    REQUIRE(facade.alerts().history_size() == 1);

    REQUIRE(facade.publish(reading, "Minsk", at_minutes(0)) == 1);
    REQUIRE(facade.alerts().history_size() == 2);
    REQUIRE(facade.subscriptions().delivered_count() == 1);

    const SensorReading cool("temp-1", SensorType::Temperature, 20.0, "C",
                             at_minutes(0));
    REQUIRE(facade.publish(cool, "Minsk", at_minutes(0)) == 0);
    REQUIRE(facade.alerts().history_size() == 2);
    REQUIRE(facade.subscriptions().delivered_count() == 1);
}

TEST_CASE("Weather facade accepts a custom provider", "[services][facade]") {
    const auto provider = std::make_shared<SimulatedForecastProvider>(
        ForecastModel("small", "0.1", 5.0, 3, 1.0));
    const WeatherFacade facade(provider);

    REQUIRE(facade.forecasts().provider_name() == "small 0.1");
}

TEST_CASE("Station service configures sensors and records readings",
          "[services][station]") {
    StationService service;
    service.register_station(
        make_station("st-1", "Minsk Main", 53.9, 27.5667));

    REQUIRE(service.add_sensor("st-1", make_temperature_sensor()));
    REQUIRE_FALSE(service.add_sensor("st-1", make_temperature_sensor()));

    const SensorReading reading =
        service.record("st-1", "temp-1", 12.5, at_minutes(0));
    REQUIRE(reading.value() == Approx(12.5));
    REQUIRE(reading.type() == SensorType::Temperature);
    REQUIRE(service.latest_reading("st-1", SensorType::Temperature).value() ==
            Approx(12.5));

    REQUIRE_THROWS_AS(service.add_sensor("missing", make_temperature_sensor()),
                      InvalidStationException);
    REQUIRE_THROWS_AS(
        service.record("missing", "temp-1", 1.0, at_minutes(0)),
        InvalidStationException);

    WeatherStation inactive =
        make_station("st-2", "Minsk North", 53.95, 27.6);
    inactive.set_status(StationStatus::Maintenance);
    service.register_station(inactive);
    service.add_sensor("st-2", make_temperature_sensor());
    REQUIRE_THROWS_AS(service.record("st-2", "temp-1", 1.0, at_minutes(0)),
                      SensorUnavailableException);
}
