#include "catch.hpp"

#include "Alert.hpp"
#include "AlertHistory.hpp"
#include "AlertLevel.hpp"
#include "AlertRule.hpp"
#include "Constants.hpp"
#include "Enums.hpp"
#include "SensorReading.hpp"
#include "WeatherExceptions.hpp"
#include "test_factories.hpp"

#include <cmath>
#include <limits>
#include <string>

namespace {

AlertLevel make_warning() {
    return AlertLevel(AlertSeverity::Warning, "Weather warning");
}

AlertLevel make_watch() {
    return AlertLevel(AlertSeverity::Watch, "Weather watch");
}

SensorReading reading(SensorType type, double value,
                      ReadingQuality quality = ReadingQuality::Good) {
    return SensorReading("s-1", type, value, "unit", at_minutes(0), quality);
}

Alert make_alert(const std::string& id, const AlertLevel& level,
                 const std::string& region, int issued_at, int expires_at) {
    return Alert(id, level, region, "Title", "Message", at_minutes(issued_at),
                 at_minutes(expires_at), "rule-1");
}

}

TEST_CASE("Alert rule stores its condition", "[alerts][rules]") {
    AlertRule rule("rule-1", "Wind gusts", make_warning(), SensorType::Wind,
                   ComparisonOperator::GreaterThan, 20.0, "Minsk");

    REQUIRE(rule.id() == "rule-1");
    REQUIRE(rule.name() == "Wind gusts");
    REQUIRE(rule.level().severity() == AlertSeverity::Warning);
    REQUIRE(rule.region() == "Minsk");
    REQUIRE(rule.metric() == SensorType::Wind);
    REQUIRE(rule.comparison() == ComparisonOperator::GreaterThan);
    REQUIRE(rule.threshold() == Approx(20.0));
    REQUIRE(rule.duration_minutes() == DEFAULT_ALERT_DURATION_MINUTES);
    REQUIRE(rule.is_enabled());
    REQUIRE(rule.describe() ==
            "rule-1 Wind gusts [Minsk]: wind > 20.0 (warning)");

    rule.disable();
    REQUIRE_FALSE(rule.is_enabled());
    rule.enable();
    REQUIRE(rule.is_enabled());
}

TEST_CASE("Alert rule filters by region", "[alerts][rules]") {
    const AlertRule local("rule-1", "Wind gusts", make_warning(),
                          SensorType::Wind, ComparisonOperator::GreaterThan,
                          20.0, "Minsk");
    const AlertRule global("rule-2", "Wind gusts", make_warning(),
                           SensorType::Wind, ComparisonOperator::GreaterThan,
                           20.0);

    REQUIRE(local.applies_to_region("Minsk"));
    REQUIRE_FALSE(local.applies_to_region("Grodno"));
    REQUIRE(global.applies_to_region("Minsk"));
    REQUIRE(global.applies_to_region(""));
    REQUIRE(global.describe() ==
            "rule-2 Wind gusts [all]: wind > 20.0 (warning)");
}

TEST_CASE("Alert rule compares readings", "[alerts][rules]") {
    const AlertRule greater("r1", "Greater", make_warning(), SensorType::Wind,
                            ComparisonOperator::GreaterThan, 20.0);
    REQUIRE(greater.triggers(reading(SensorType::Wind, 25.0)));
    REQUIRE_FALSE(greater.triggers(reading(SensorType::Wind, 20.0)));
    REQUIRE_FALSE(greater.triggers(reading(SensorType::Wind, 19.0)));

    const AlertRule greater_equal("r2", "Greater equal", make_warning(),
                                  SensorType::Wind,
                                  ComparisonOperator::GreaterOrEqual, 20.0);
    REQUIRE(greater_equal.triggers(reading(SensorType::Wind, 20.0)));
    REQUIRE_FALSE(greater_equal.triggers(reading(SensorType::Wind, 19.9)));

    const AlertRule less("r3", "Less", make_warning(), SensorType::Wind,
                         ComparisonOperator::LessThan, 10.0);
    REQUIRE(less.triggers(reading(SensorType::Wind, 5.0)));
    REQUIRE_FALSE(less.triggers(reading(SensorType::Wind, 10.0)));

    const AlertRule less_equal("r4", "Less equal", make_warning(),
                               SensorType::Wind,
                               ComparisonOperator::LessOrEqual, 10.0);
    REQUIRE(less_equal.triggers(reading(SensorType::Wind, 10.0)));
    REQUIRE_FALSE(less_equal.triggers(reading(SensorType::Wind, 10.1)));

    const AlertRule equal("r5", "Equal", make_warning(), SensorType::Wind,
                          ComparisonOperator::Equal, 10.0);
    REQUIRE(equal.triggers(reading(SensorType::Wind, 10.0)));
    REQUIRE(equal.triggers(reading(SensorType::Wind, 10.0 + 1e-10)));
    REQUIRE_FALSE(equal.triggers(reading(SensorType::Wind, 10.1)));
}

TEST_CASE("Alert rule ignores irrelevant readings", "[alerts][rules]") {
    AlertRule rule("rule-1", "Wind gusts", make_warning(), SensorType::Wind,
                   ComparisonOperator::GreaterThan, 20.0);

    REQUIRE_FALSE(rule.triggers(reading(SensorType::Temperature, 25.0)));
    REQUIRE_FALSE(rule.triggers(
        reading(SensorType::Wind, 25.0, ReadingQuality::Bad)));

    rule.disable();
    REQUIRE_FALSE(rule.triggers(reading(SensorType::Wind, 25.0)));
}

TEST_CASE("Alert rule combines metric and region", "[alerts][rules]") {
    const AlertRule local("rule-1", "Wind gusts", make_warning(),
                          SensorType::Wind, ComparisonOperator::GreaterThan,
                          20.0, "Minsk");
    const AlertRule global("rule-2", "Wind gusts", make_warning(),
                           SensorType::Wind, ComparisonOperator::GreaterThan,
                           20.0);

    REQUIRE(local.matches(reading(SensorType::Wind, 25.0), "Minsk"));
    REQUIRE_FALSE(local.matches(reading(SensorType::Wind, 25.0), "Grodno"));
    REQUIRE_FALSE(local.matches(reading(SensorType::Wind, 15.0), "Minsk"));
    REQUIRE(global.matches(reading(SensorType::Wind, 25.0), "Grodno"));
}

TEST_CASE("Alert rule rejects invalid conditions", "[alerts][rules]") {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double infinity = std::numeric_limits<double>::infinity();

    REQUIRE_THROWS_AS(
        AlertRule("", "Wind", make_warning(), SensorType::Wind,
                  ComparisonOperator::GreaterThan, 20.0),
        InvalidAlertException);
    REQUIRE_THROWS_AS(
        AlertRule("r1", "", make_warning(), SensorType::Wind,
                  ComparisonOperator::GreaterThan, 20.0),
        InvalidAlertException);
    REQUIRE_THROWS_AS(
        AlertRule("r1", "Wind", make_warning(), SensorType::Wind,
                  ComparisonOperator::GreaterThan, nan),
        InvalidAlertException);
    REQUIRE_THROWS_AS(
        AlertRule("r1", "Wind", make_warning(), SensorType::Wind,
                  ComparisonOperator::GreaterThan, infinity),
        InvalidAlertException);
    REQUIRE_THROWS_AS(
        AlertRule("r1", "Wind", make_warning(), SensorType::Wind,
                  ComparisonOperator::GreaterThan, 20.0, "", 0),
        InvalidAlertException);
}

TEST_CASE("Alert rule stores a custom duration", "[alerts][rules]") {
    const AlertRule rule("r1", "Wind", make_warning(), SensorType::Wind,
                         ComparisonOperator::GreaterThan, 20.0, "", 45);

    REQUIRE(rule.duration_minutes() == 45);
}

TEST_CASE("Alert stores its content and timing", "[alerts]") {
    const Alert alert("a-1", make_warning(), "Minsk", "Storm",
                      "Strong wind expected", at_minutes(0), at_minutes(120),
                      "rule-1");

    REQUIRE(alert.id() == "a-1");
    REQUIRE(alert.level().severity() == AlertSeverity::Warning);
    REQUIRE(alert.region() == "Minsk");
    REQUIRE(alert.title() == "Storm");
    REQUIRE(alert.message() == "Strong wind expected");
    REQUIRE(alert.issued_at() == at_minutes(0));
    REQUIRE(alert.expires_at() == at_minutes(120));
    REQUIRE(alert.source_rule_id() == "rule-1");
    REQUIRE(alert.describe() ==
            "warning [Minsk] Storm: Strong wind expected");
}

TEST_CASE("Alert describes a global scope", "[alerts]") {
    const Alert alert("a-1", make_warning(), "", "Storm", "Strong wind",
                      at_minutes(0), at_minutes(120));

    REQUIRE(alert.describe() ==
            "warning [all regions] Storm: Strong wind");
}

TEST_CASE("Alert checks its lifetime", "[alerts]") {
    const Alert alert("a-1", make_warning(), "Minsk", "Storm", "Strong wind",
                      at_minutes(10), at_minutes(100));

    REQUIRE(alert.is_active(at_minutes(10)));
    REQUIRE(alert.is_active(at_minutes(50)));
    REQUIRE(alert.is_active(at_minutes(100)));
    REQUIRE_FALSE(alert.is_active(at_minutes(9)));
    REQUIRE_FALSE(alert.is_active(at_minutes(101)));

    REQUIRE_FALSE(alert.is_expired(at_minutes(100)));
    REQUIRE(alert.is_expired(at_minutes(101)));
}

TEST_CASE("Alert reports criticality", "[alerts]") {
    const Alert warning("a-1", make_warning(), "Minsk", "Storm", "Strong wind",
                        at_minutes(0), at_minutes(100));
    const Alert watch("a-2", make_watch(), "Minsk", "Watch", "Keep an eye",
                      at_minutes(0), at_minutes(100));

    REQUIRE(warning.is_critical());
    REQUIRE_FALSE(watch.is_critical());
}

TEST_CASE("Alert rejects invalid content", "[alerts]") {
    REQUIRE_THROWS_AS(
        Alert("", make_warning(), "Minsk", "Storm", "Strong wind",
              at_minutes(0), at_minutes(10)),
        InvalidAlertException);
    REQUIRE_THROWS_AS(
        Alert("a-1", make_warning(), "Minsk", "", "Strong wind",
              at_minutes(0), at_minutes(10)),
        InvalidAlertException);
    REQUIRE_THROWS_AS(
        Alert("a-1", make_warning(), "Minsk", "Storm", "", at_minutes(0),
              at_minutes(10)),
        InvalidAlertException);
    REQUIRE_THROWS_AS(
        Alert("a-1", make_warning(), "Minsk", "Storm", "Strong wind",
              at_minutes(10), at_minutes(9)),
        InvalidAlertException);
    REQUIRE_NOTHROW(
        Alert("a-1", make_warning(), "Minsk", "Storm", "Strong wind",
              at_minutes(10), at_minutes(10)));
}

TEST_CASE("Alert history stores unique alerts", "[alerts][history]") {
    AlertHistory history;
    const Alert alert = make_alert("a-1", make_warning(), "Minsk", 0, 100);

    REQUIRE(history.empty());
    REQUIRE(history.size() == 0);
    REQUIRE(history.find("a-1") == nullptr);
    REQUIRE(history.add(alert));
    REQUIRE_FALSE(history.add(alert));
    REQUIRE_FALSE(history.empty());
    REQUIRE(history.size() == 1);
    REQUIRE(history.alerts().size() == 1);

    const Alert* found = history.find("a-1");
    REQUIRE(found != nullptr);
    REQUIRE(found->title() == "Title");
    REQUIRE(history.find("a-2") == nullptr);

    REQUIRE(history.remove("a-1"));
    REQUIRE_FALSE(history.remove("a-1"));
    REQUIRE(history.empty());
}

TEST_CASE("Alert history enforces a size limit", "[alerts][history]") {
    AlertHistory history;
    history.set_max_entries(2);

    REQUIRE(history.max_entries() == 2);
    history.add(make_alert("a-1", make_warning(), "Minsk", 0, 100));
    history.add(make_alert("a-2", make_warning(), "Minsk", 0, 100));
    history.add(make_alert("a-3", make_warning(), "Minsk", 0, 100));

    REQUIRE(history.size() == 2);
    REQUIRE(history.find("a-1") == nullptr);
    REQUIRE(history.find("a-3") != nullptr);
}

TEST_CASE("Alert history finds active alerts", "[alerts][history]") {
    AlertHistory history;
    history.add(make_alert("a-1", make_warning(), "Minsk", 0, 60));
    history.add(make_alert("a-2", make_watch(), "Minsk", 30, 120));

    REQUIRE(history.active_at(at_minutes(40)).size() == 2);
    REQUIRE(history.active_at(at_minutes(100)).size() == 1);
    REQUIRE(history.active_at(at_minutes(130)).empty());
}

TEST_CASE("Alert history purges expired alerts", "[alerts][history]") {
    AlertHistory history;
    history.add(make_alert("a-1", make_warning(), "Minsk", 0, 60));
    history.add(make_alert("a-2", make_watch(), "Minsk", 30, 120));

    REQUIRE(history.purge_expired(at_minutes(100)) == 1);
    REQUIRE(history.size() == 1);
    REQUIRE(history.find("a-1") == nullptr);
    REQUIRE(history.find("a-2") != nullptr);

    REQUIRE(history.purge_expired(at_minutes(200)) == 1);
    REQUIRE(history.empty());
    REQUIRE(history.purge_expired(at_minutes(300)) == 0);
}

TEST_CASE("Alert history filters by region", "[alerts][history]") {
    AlertHistory history;
    history.add(make_alert("a-1", make_warning(), "Minsk", 0, 100));
    history.add(make_alert("a-2", make_watch(), "Grodno", 0, 100));
    history.add(make_alert("a-3", make_watch(), "", 0, 100));

    REQUIRE(history.for_region("Minsk").size() == 2);
    REQUIRE(history.for_region("Grodno").size() == 2);
    REQUIRE(history.for_region("Brest").size() == 1);
}

TEST_CASE("Alert history counts by severity", "[alerts][history]") {
    AlertHistory history;
    history.add(
        make_alert("a-1", AlertLevel(AlertSeverity::Info, "Info"), "Minsk", 0, 100));
    history.add(
        make_alert("a-2", make_watch(), "Minsk", 0, 100));
    history.add(
        make_alert("a-3", make_warning(), "Minsk", 0, 100));
    history.add(make_alert(
        "a-4", AlertLevel(AlertSeverity::Emergency, "Emergency"), "Minsk", 0,
        100));

    REQUIRE(history.critical_count() == 2);
    REQUIRE(history.count_at_least(make_warning()) == 2);
    REQUIRE(history.count_at_least(make_watch()) == 3);
    REQUIRE(history.count_at_least(
                AlertLevel(AlertSeverity::Info, "Info")) == 4);
    REQUIRE(history.summary() == "4 alerts, 2 critical");
}

TEST_CASE("Alert rule enums have readable names", "[alerts][rules]") {
    REQUIRE(to_string(ComparisonOperator::GreaterThan) == ">");
    REQUIRE(to_string(ComparisonOperator::GreaterOrEqual) == ">=");
    REQUIRE(to_string(ComparisonOperator::LessThan) == "<");
    REQUIRE(to_string(ComparisonOperator::LessOrEqual) == "<=");
    REQUIRE(to_string(ComparisonOperator::Equal) == "==");
}

TEST_CASE("Alert rule and history errors are weather exceptions",
          "[alerts][rules]") {
    REQUIRE_THROWS_AS(
        AlertRule("", "Wind", make_warning(), SensorType::Wind,
                  ComparisonOperator::GreaterThan, 20.0),
        WeatherException);
    REQUIRE_THROWS_AS(
        Alert("", make_warning(), "Minsk", "Storm", "Wind", at_minutes(0),
              at_minutes(10)),
        WeatherException);
}
