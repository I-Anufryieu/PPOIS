#include "catch.hpp"

#include "Alert.hpp"
#include "AlertChannel.hpp"
#include "AlertEngine.hpp"
#include "AlertLevel.hpp"
#include "AlertRule.hpp"
#include "Constants.hpp"
#include "Enums.hpp"
#include "Notification.hpp"
#include "NotificationService.hpp"
#include "SensorReading.hpp"
#include "Subscriber.hpp"
#include "User.hpp"
#include "WeatherExceptions.hpp"
#include "test_factories.hpp"

#include <string>
#include <vector>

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
    return Alert(id, level, region, "Storm", "Strong wind expected",
                 at_minutes(issued_at), at_minutes(expires_at), "rule-1");
}

Subscriber make_subscriber(const std::string& id, const std::string& region,
                           const AlertLevel& level, bool sms = false) {
    Subscriber subscriber(
        User(id, "User " + id, id + "@example.com"), region, level);
    subscriber.add_channel(
        AlertChannel(ChannelType::Email, id + "@example.com"));
    if (sms) {
        subscriber.add_channel(AlertChannel(ChannelType::Sms, "+375-" + id));
    }
    return subscriber;
}

AlertRule make_wind_rule(const std::string& id, double threshold,
                         const std::string& region = "") {
    return AlertRule(id, "Wind gusts", make_warning(), SensorType::Wind,
                     ComparisonOperator::GreaterThan, threshold, region);
}

}

TEST_CASE("Alert engine manages its rules", "[alerts][engine]") {
    AlertEngine engine;
    const AlertRule rule = make_wind_rule("wind", 20.0, "Minsk");

    REQUIRE(engine.rule_count() == 0);
    REQUIRE(engine.rules().empty());
    REQUIRE(engine.find_rule("wind") == nullptr);
    REQUIRE(engine.add_rule(rule));
    REQUIRE_FALSE(engine.add_rule(rule));
    REQUIRE(engine.rule_count() == 1);
    REQUIRE(engine.rules().size() == 1);

    const AlertRule* found = engine.find_rule("wind");
    REQUIRE(found != nullptr);
    REQUIRE(found->name() == "Wind gusts");

    REQUIRE(engine.remove_rule("wind"));
    REQUIRE_FALSE(engine.remove_rule("wind"));
    REQUIRE(engine.rule_count() == 0);
}

TEST_CASE("Alert engine creates alerts from matching rules",
          "[alerts][engine]") {
    AlertEngine engine;
    engine.add_rule(make_wind_rule("wind", 20.0, "Minsk"));

    const std::vector<Alert> alerts =
        engine.evaluate(reading(SensorType::Wind, 25.0), "Minsk",
                        at_minutes(0));

    REQUIRE(alerts.size() == 1);
    const Alert& alert = alerts.front();
    REQUIRE(alert.id() == "wind-1");
    REQUIRE(alert.level().severity() == AlertSeverity::Warning);
    REQUIRE(alert.region() == "Minsk");
    REQUIRE(alert.title() == "Wind gusts");
    REQUIRE(alert.message() == "wind 25.0 > 20.0");
    REQUIRE(alert.issued_at() == at_minutes(0));
    REQUIRE(alert.expires_at() ==
            at_minutes(DEFAULT_ALERT_DURATION_MINUTES));
    REQUIRE(alert.source_rule_id() == "wind");

    REQUIRE(engine.history().size() == 1);
    REQUIRE(engine.history().find("wind-1") != nullptr);
}

TEST_CASE("Alert engine uses the rule duration by default",
          "[alerts][engine]") {
    AlertEngine engine;
    engine.add_rule(AlertRule("wind", "Wind gusts", make_warning(),
                              SensorType::Wind, ComparisonOperator::GreaterThan,
                              20.0, "Minsk", 45));

    const std::vector<Alert> alerts =
        engine.evaluate(reading(SensorType::Wind, 25.0), "Minsk",
                        at_minutes(0));

    REQUIRE(alerts.size() == 1);
    REQUIRE(alerts.front().expires_at() == at_minutes(45));
}

TEST_CASE("Alert engine ignores non-matching readings", "[alerts][engine]") {
    AlertEngine engine;
    AlertRule rule = make_wind_rule("wind", 20.0, "Minsk");
    engine.add_rule(rule);

    REQUIRE(engine.evaluate(reading(SensorType::Wind, 10.0), "Minsk",
                            at_minutes(0))
                .empty());
    REQUIRE(engine.evaluate(reading(SensorType::Wind, 25.0), "Grodno",
                            at_minutes(0))
                .empty());
    REQUIRE(engine.evaluate(reading(SensorType::Wind, 25.0, ReadingQuality::Bad),
                            "Minsk", at_minutes(0))
                .empty());
    REQUIRE(engine.history().empty());

    rule.disable();
    engine.remove_rule("wind");
    engine.add_rule(rule);
    REQUIRE(engine.evaluate(reading(SensorType::Wind, 25.0), "Minsk",
                            at_minutes(0))
                .empty());
}

TEST_CASE("Alert engine generates one alert per triggered rule",
          "[alerts][engine]") {
    AlertEngine engine;
    engine.add_rule(make_wind_rule("wind20", 20.0));
    engine.add_rule(make_wind_rule("wind15", 15.0));

    const std::vector<Alert> alerts =
        engine.evaluate(reading(SensorType::Wind, 25.0), "Minsk",
                        at_minutes(0));

    REQUIRE(alerts.size() == 2);
    REQUIRE(alerts[0].id() == "wind20-1");
    REQUIRE(alerts[1].id() == "wind15-2");
    REQUIRE(engine.history().size() == 2);

    const std::vector<Alert> repeated =
        engine.evaluate(reading(SensorType::Wind, 25.0), "Minsk",
                        at_minutes(10));
    REQUIRE(repeated.size() == 2);
    REQUIRE(repeated[0].id() == "wind20-3");
    REQUIRE(repeated[1].id() == "wind15-4");
    REQUIRE(engine.history().size() == 4);
}

TEST_CASE("Alert engine supports a custom duration", "[alerts][engine]") {
    AlertEngine engine;
    engine.add_rule(make_wind_rule("wind", 20.0));

    const std::vector<Alert> alerts = engine.evaluate(
        reading(SensorType::Wind, 25.0), "Minsk", at_minutes(10), 30);
    REQUIRE(alerts.size() == 1);
    REQUIRE(alerts.front().expires_at() == at_minutes(40));

    REQUIRE_THROWS_AS(engine.evaluate(reading(SensorType::Wind, 25.0),
                                      "Minsk", at_minutes(0), 0),
                      InvalidAlertException);
    REQUIRE_THROWS_AS(engine.evaluate(reading(SensorType::Wind, 25.0),
                                      "Minsk", at_minutes(0), -5),
                      InvalidAlertException);
    REQUIRE(engine.history().size() == 1);
}

TEST_CASE("Alert engine exposes its history", "[alerts][engine]") {
    AlertEngine engine;

    REQUIRE(engine.history().add(
        make_alert("manual", make_warning(), "Minsk", 0, 10)));
    REQUIRE(engine.history().size() == 1);

    const AlertEngine& const_engine = engine;
    REQUIRE(const_engine.history().find("manual") != nullptr);
    REQUIRE(const_engine.history().size() == 1);
}

TEST_CASE("Notification starts pending and describes itself", "[alerts][notify]") {
    const Notification notification(
        make_alert("a-1", make_warning(), "Minsk", 0, 100),
        User("u1", "Alice", "alice@example.com"),
        AlertChannel(ChannelType::Email, "alice@example.com"), at_minutes(0));

    REQUIRE(notification.alert().id() == "a-1");
    REQUIRE(notification.recipient().name() == "Alice");
    REQUIRE(notification.channel().type() == ChannelType::Email);
    REQUIRE(notification.created_at() == at_minutes(0));
    REQUIRE(notification.is_pending());
    REQUIRE_FALSE(notification.is_delivered());
    REQUIRE_FALSE(notification.is_failed());
    REQUIRE(notification.status() == NotificationStatus::Pending);
    REQUIRE(notification.attempts() == 0);
    REQUIRE(notification.failure_reason().empty());
    REQUIRE(notification.describe() ==
            "email to Alice: Storm (pending)");
    REQUIRE_THROWS_AS(notification.delivered_at(), InvalidAlertException);
}

TEST_CASE("Notification can be delivered", "[alerts][notify]") {
    Notification notification(
        make_alert("a-1", make_warning(), "Minsk", 0, 100),
        User("u1", "Alice", "alice@example.com"),
        AlertChannel(ChannelType::Email, "alice@example.com"), at_minutes(0));

    notification.mark_delivered(at_minutes(5));

    REQUIRE(notification.is_delivered());
    REQUIRE(notification.status() == NotificationStatus::Delivered);
    REQUIRE(notification.delivered_at() == at_minutes(5));
    REQUIRE(notification.describe() ==
            "email to Alice: Storm (delivered)");
    REQUIRE_THROWS_AS(notification.mark_delivered(at_minutes(6)),
                      InvalidAlertException);
    REQUIRE_THROWS_AS(notification.mark_failed("late"),
                      InvalidAlertException);
}

TEST_CASE("Notification can fail", "[alerts][notify]") {
    Notification notification(
        make_alert("a-1", make_warning(), "Minsk", 0, 100),
        User("u1", "Alice", "alice@example.com"),
        AlertChannel(ChannelType::Sms, "+375291234567"), at_minutes(0));

    notification.mark_failed("smtp down");

    REQUIRE(notification.is_failed());
    REQUIRE(notification.status() == NotificationStatus::Failed);
    REQUIRE(notification.attempts() == 1);
    REQUIRE(notification.failure_reason() == "smtp down");
    REQUIRE(notification.describe() == "sms to Alice: Storm (failed)");
    REQUIRE_THROWS_AS(notification.delivered_at(), InvalidAlertException);
    REQUIRE_THROWS_AS(notification.mark_failed("again"),
                      InvalidAlertException);
    REQUIRE_THROWS_AS(notification.mark_delivered(at_minutes(1)),
                      InvalidAlertException);
}

TEST_CASE("Notification validates its transitions", "[alerts][notify]") {
    Notification notification(
        make_alert("a-1", make_warning(), "Minsk", 0, 100),
        User("u1", "Alice", "alice@example.com"),
        AlertChannel(ChannelType::Push, "device-1"), at_minutes(10));

    REQUIRE_THROWS_AS(notification.mark_delivered(at_minutes(9)),
                      InvalidAlertException);
    REQUIRE_THROWS_AS(notification.mark_failed(""), InvalidAlertException);
    REQUIRE(notification.is_pending());
}

TEST_CASE("Notification service prepares messages for a subscriber",
          "[alerts][notify]") {
    NotificationService service;
    const Alert alert = make_alert("a-1", make_warning(), "Minsk", 0, 100);
    const Subscriber subscriber =
        make_subscriber("u1", "Minsk", make_warning(), true);

    const std::vector<Notification> prepared =
        service.prepare(alert, subscriber, at_minutes(0));
    REQUIRE(prepared.size() == 2);
    REQUIRE(prepared.front().is_pending());
    REQUIRE(prepared.front().channel().type() == ChannelType::Email);
    REQUIRE(service.empty());

    REQUIRE(service.notify(alert, subscriber, at_minutes(0)) == 2);
    REQUIRE(service.size() == 2);
    REQUIRE(service.delivered_count() == 2);
    REQUIRE(service.failed_count() == 0);
    REQUIRE_FALSE(service.empty());
    REQUIRE(service.sent().front().is_delivered());
    REQUIRE(service.sent().front().delivered_at() == at_minutes(0));
    REQUIRE(service.sent().front().alert().id() == "a-1");
    REQUIRE(service.sent().front().recipient().name() == "User u1");

    service.clear();
    REQUIRE(service.empty());
    REQUIRE(service.size() == 0);
}

TEST_CASE("Notification service filters subscribers", "[alerts][notify]") {
    NotificationService service;
    const Alert alert = make_alert("a-1", make_warning(), "Minsk", 0, 100);

    const Subscriber watch =
        make_subscriber("u1", "Minsk", make_watch());
    const Subscriber emergency = make_subscriber(
        "u2", "Minsk", AlertLevel(AlertSeverity::Emergency, "Emergency"));
    const Subscriber other_region =
        make_subscriber("u3", "Grodno", make_warning());

    REQUIRE(service.notify(alert, watch, at_minutes(0)) == 1);
    REQUIRE(service.notify(alert, emergency, at_minutes(0)) == 0);
    REQUIRE(service.notify(alert, other_region, at_minutes(0)) == 0);
    REQUIRE(service.size() == 1);
}

TEST_CASE("Notification service delivers global alerts", "[alerts][notify]") {
    NotificationService service;
    const Alert global =
        make_alert("a-1", make_warning(), "", 0, 100);
    const Subscriber local =
        make_subscriber("u1", "Minsk", make_warning());

    REQUIRE(service.prepare(global, local, at_minutes(0)).size() == 1);
    REQUIRE(service.notify(global, local, at_minutes(0)) == 1);
}

TEST_CASE("Notification service skips disabled channels", "[alerts][notify]") {
    NotificationService service;
    const Alert alert = make_alert("a-1", make_warning(), "Minsk", 0, 100);

    Subscriber subscriber(User("u1", "Alice", "alice@example.com"), "Minsk",
                          make_warning());
    subscriber.add_channel(AlertChannel(ChannelType::Email,
                                        "alice@example.com", false));
    subscriber.add_channel(
        AlertChannel(ChannelType::Sms, "+375291234567"));

    REQUIRE(service.notify(alert, subscriber, at_minutes(0)) == 1);
    REQUIRE(service.sent().front().channel().type() == ChannelType::Sms);
}

TEST_CASE("Notification service sends to many subscribers",
          "[alerts][notify]") {
    NotificationService service;
    const Alert alert = make_alert("a-1", make_warning(), "Minsk", 0, 100);
    const Alert global = make_alert("a-2", make_warning(), "", 0, 100);

    std::vector<Subscriber> subscribers;
    subscribers.push_back(
        make_subscriber("u1", "Minsk", make_warning(), true));
    subscribers.push_back(
        make_subscriber("u2", "Grodno", make_warning()));

    REQUIRE(service.notify_all(alert, subscribers, at_minutes(0)) == 2);
    REQUIRE(service.size() == 2);
    REQUIRE(service.notify_all(global, subscribers, at_minutes(10)) == 3);
    REQUIRE(service.size() == 5);
    REQUIRE(service.delivered_count() == 5);
}

TEST_CASE("Notification statuses have readable names", "[alerts][notify]") {
    REQUIRE(to_string(NotificationStatus::Pending) == "pending");
    REQUIRE(to_string(NotificationStatus::Delivered) == "delivered");
    REQUIRE(to_string(NotificationStatus::Failed) == "failed");
}

TEST_CASE("Alert engine and notification errors are weather exceptions",
          "[alerts][engine]") {
    AlertEngine engine;
    engine.add_rule(make_wind_rule("wind", 20.0));

    REQUIRE_THROWS_AS(engine.evaluate(reading(SensorType::Wind, 25.0),
                                      "Minsk", at_minutes(0), 0),
                      WeatherException);

    Notification notification(
        make_alert("a-1", make_warning(), "Minsk", 0, 100),
        User("u1", "Alice", "alice@example.com"),
        AlertChannel(ChannelType::Email, "alice@example.com"), at_minutes(5));
    REQUIRE_THROWS_AS(notification.mark_delivered(at_minutes(4)),
                      WeatherException);
}
