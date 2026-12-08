#include "catch.hpp"

#include "AlertChannel.hpp"
#include "AlertLevel.hpp"
#include "Constants.hpp"
#include "Enums.hpp"
#include "Subscriber.hpp"
#include "User.hpp"
#include "WeatherExceptions.hpp"
#include "test_factories.hpp"

namespace {

User make_user() {
    return User("u1", "Alice", "alice@example.com");
}

AlertLevel make_warning() {
    return AlertLevel(AlertSeverity::Warning, "Weather warning");
}

}

TEST_CASE("Alert level ranks severities", "[alerts]") {
    const AlertLevel info(AlertSeverity::Info, "Info");
    const AlertLevel advisory(AlertSeverity::Advisory, "Advisory");
    const AlertLevel watch(AlertSeverity::Watch, "Watch");
    const AlertLevel warning(AlertSeverity::Warning, "Weather warning");
    const AlertLevel emergency(AlertSeverity::Emergency, "Emergency");

    REQUIRE(info.priority() == MIN_ALERT_PRIORITY);
    REQUIRE(advisory.priority() == 2);
    REQUIRE(watch.priority() == 3);
    REQUIRE(warning.priority() == 4);
    REQUIRE(emergency.priority() == MAX_ALERT_PRIORITY);

    REQUIRE_FALSE(info.is_critical());
    REQUIRE_FALSE(watch.is_critical());
    REQUIRE(warning.is_critical());
    REQUIRE(emergency.is_critical());

    REQUIRE(warning.is_at_least(warning));
    REQUIRE(warning.is_at_least(watch));
    REQUIRE_FALSE(watch.is_at_least(warning));
    REQUIRE(emergency.is_at_least(info));
}

TEST_CASE("Alert level describes itself", "[alerts]") {
    const AlertLevel warning(AlertSeverity::Warning, "Weather warning");

    REQUIRE(warning.severity() == AlertSeverity::Warning);
    REQUIRE(warning.label() == "Weather warning");
    REQUIRE(warning.describe() == "4/5 warning: Weather warning");
}

TEST_CASE("Alert level rejects an empty label", "[alerts]") {
    REQUIRE_THROWS_AS(AlertLevel(AlertSeverity::Info, ""),
                      InvalidAlertException);
}

TEST_CASE("Alert channel stores its destination and state", "[alerts]") {
    AlertChannel email(ChannelType::Email, "alice@example.com");

    REQUIRE(email.type() == ChannelType::Email);
    REQUIRE(email.destination() == "alice@example.com");
    REQUIRE(email.is_enabled());
    REQUIRE(email.describe() == "email: alice@example.com (enabled)");

    email.disable();
    REQUIRE_FALSE(email.is_enabled());
    REQUIRE(email.describe() == "email: alice@example.com (disabled)");

    email.enable();
    REQUIRE(email.is_enabled());
}

TEST_CASE("Alert channel stores its delivery policy", "[alerts]") {
    AlertChannel sms(ChannelType::Sms, "+375291234567", true, 3, 5);

    REQUIRE(sms.priority() == 3);
    REQUIRE(sms.retry_limit() == 5);
    REQUIRE(sms.describe() ==
            "sms: +375291234567 (enabled), priority 3, retries 5");

    const AlertChannel email(ChannelType::Email, "alice@example.com");
    REQUIRE(email.priority() == 1);
    REQUIRE(email.retry_limit() == 3);
}

TEST_CASE("Alert channel rejects an empty destination", "[alerts]") {
    REQUIRE_THROWS_AS(AlertChannel(ChannelType::Sms, ""),
                      InvalidAlertException);
}

TEST_CASE("Alert channel rejects an invalid delivery policy", "[alerts]") {
    REQUIRE_THROWS_AS(
        AlertChannel(ChannelType::Sms, "+375", true, 0, 3),
        InvalidAlertException);
    REQUIRE_THROWS_AS(
        AlertChannel(ChannelType::Sms, "+375", true, 6, 3),
        InvalidAlertException);
    REQUIRE_THROWS_AS(
        AlertChannel(ChannelType::Sms, "+375", true, 1, -1),
        InvalidAlertException);
}

TEST_CASE("User stores identity and validates email", "[alerts]") {
    const User user = make_user();

    REQUIRE(user.id() == "u1");
    REQUIRE(user.name() == "Alice");
    REQUIRE(user.email() == "alice@example.com");
    REQUIRE(user.describe() == "Alice <alice@example.com> (u1)");
}

TEST_CASE("User stores contact details", "[alerts]") {
    const User user("u1", "Alice", "alice@example.com", "+375291234567",
                    at_minutes(30), false);

    REQUIRE(user.phone() == "+375291234567");
    REQUIRE(user.created_at() == at_minutes(30));
    REQUIRE_FALSE(user.is_active());
    REQUIRE(user.describe() ==
            "Alice <alice@example.com> (u1), phone +375291234567 (inactive)");
}

TEST_CASE("User rejects invalid identity", "[alerts]") {
    REQUIRE_THROWS_AS(User("", "Alice", "alice@example.com"),
                      InvalidAlertException);
    REQUIRE_THROWS_AS(User("u1", "", "alice@example.com"),
                      InvalidAlertException);
    REQUIRE_THROWS_AS(User("u1", "Alice", ""), InvalidAlertException);
    REQUIRE_THROWS_AS(User("u1", "Alice", "alice"), InvalidAlertException);
    REQUIRE_THROWS_AS(User("u1", "Alice", "@example.com"),
                      InvalidAlertException);
    REQUIRE_THROWS_AS(User("u1", "Alice", "alice@"), InvalidAlertException);
    REQUIRE_THROWS_AS(User("u1", "Alice", "alice@example"),
                      InvalidAlertException);
    REQUIRE_THROWS_AS(User("u1", "Alice", "alice@example."),
                      InvalidAlertException);
}

TEST_CASE("Subscriber applies its minimum alert level", "[alerts]") {
    const Subscriber subscriber(make_user(), "Minsk", make_warning());

    REQUIRE(subscriber.user().name() == "Alice");
    REQUIRE(subscriber.region() == "Minsk");
    REQUIRE(subscriber.minimum_level().severity() == AlertSeverity::Warning);
    REQUIRE(subscriber.channel_count() == 0);
    REQUIRE_FALSE(subscriber.can_receive(make_warning()));
    REQUIRE(subscriber.wants(make_warning()));
    REQUIRE(subscriber.wants(AlertLevel(AlertSeverity::Emergency, "Emergency")));
    REQUIRE_FALSE(
        subscriber.wants(AlertLevel(AlertSeverity::Watch, "Watch")));
    REQUIRE(subscriber.describe() == "Alice [u1]: warning+, 0 channels");
}

TEST_CASE("Subscriber stores delivery preferences", "[alerts]") {
    const Subscriber subscriber(make_user(), "Minsk", make_warning(), "en", 5);

    REQUIRE(subscriber.language() == "en");
    REQUIRE(subscriber.max_notifications_per_day() == 5);
}

TEST_CASE("Subscriber manages its channels", "[alerts]") {
    Subscriber subscriber(make_user(), "Minsk", make_warning());

    REQUIRE(subscriber.add_channel(
        AlertChannel(ChannelType::Email, "alice@example.com")));
    REQUIRE(subscriber.add_channel(
        AlertChannel(ChannelType::Sms, "+375291234567")));
    REQUIRE_FALSE(subscriber.add_channel(
        AlertChannel(ChannelType::Email, "other@example.com")));

    REQUIRE(subscriber.has_channel(ChannelType::Email));
    REQUIRE(subscriber.has_channel(ChannelType::Sms));
    REQUIRE_FALSE(subscriber.has_channel(ChannelType::Push));
    REQUIRE(subscriber.channel_count() == 2);
    REQUIRE(subscriber.enabled_channel_count() == 2);
    REQUIRE(subscriber.can_receive(make_warning()));
    REQUIRE(subscriber.channels().size() == 2);
    REQUIRE(subscriber.channels().front().destination() == "alice@example.com");
    REQUIRE(subscriber.describe() == "Alice [u1]: warning+, 2 channels");

    REQUIRE(subscriber.disable_channel(ChannelType::Email));
    REQUIRE_FALSE(subscriber.channels().front().is_enabled());
    REQUIRE(subscriber.enabled_channel_count() == 1);
    REQUIRE(subscriber.can_receive(make_warning()));

    REQUIRE(subscriber.disable_channel(ChannelType::Sms));
    REQUIRE(subscriber.enabled_channel_count() == 0);
    REQUIRE_FALSE(subscriber.can_receive(make_warning()));

    REQUIRE_FALSE(subscriber.disable_channel(ChannelType::Push));
    REQUIRE_FALSE(subscriber.enable_channel(ChannelType::Push));
    REQUIRE(subscriber.enable_channel(ChannelType::Sms));
    REQUIRE(subscriber.enabled_channel_count() == 1);

    REQUIRE(subscriber.remove_channel(ChannelType::Email));
    REQUIRE_FALSE(subscriber.has_channel(ChannelType::Email));
    REQUIRE(subscriber.channel_count() == 1);
    REQUIRE(subscriber.describe() == "Alice [u1]: warning+, 1 channel");
    REQUIRE_FALSE(subscriber.remove_channel(ChannelType::Email));
}

TEST_CASE("Subscriber filters by region", "[alerts]") {
    const Subscriber local(make_user(), "Minsk", make_warning());
    const Subscriber global(make_user(), "", make_warning());

    REQUIRE(local.matches_region("Minsk"));
    REQUIRE_FALSE(local.matches_region("Grodno"));
    REQUIRE(global.matches_region("Minsk"));
    REQUIRE(global.matches_region(""));
}

TEST_CASE("Alert enums have readable names", "[alerts]") {
    REQUIRE(to_string(AlertSeverity::Info) == "info");
    REQUIRE(to_string(AlertSeverity::Advisory) == "advisory");
    REQUIRE(to_string(AlertSeverity::Watch) == "watch");
    REQUIRE(to_string(AlertSeverity::Warning) == "warning");
    REQUIRE(to_string(AlertSeverity::Emergency) == "emergency");

    REQUIRE(to_string(ChannelType::Email) == "email");
    REQUIRE(to_string(ChannelType::Sms) == "sms");
    REQUIRE(to_string(ChannelType::Push) == "push");
    REQUIRE(to_string(ChannelType::Webhook) == "webhook");
}

TEST_CASE("Alert errors are weather exceptions", "[alerts]") {
    REQUIRE_THROWS_AS(AlertLevel(AlertSeverity::Info, ""), WeatherException);
    REQUIRE_THROWS_AS(AlertChannel(ChannelType::Sms, ""), WeatherException);
    REQUIRE_THROWS_AS(User("", "Alice", "alice@example.com"),
                      WeatherException);
}
