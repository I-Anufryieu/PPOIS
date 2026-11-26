#include "catch.hpp"

#include "Subscription.hpp"
#include "SubscriptionPlan.hpp"
#include "TheatreException.hpp"

namespace {

SubscriptionPlan make_plan() {
    return SubscriptionPlan("Сезонный", 10, 5000.0, 30);
}

}

TEST_CASE("Subscription plan stores its data", "[subscriptions]") {
    SubscriptionPlan plan = make_plan();
    REQUIRE(plan.get_name() == "Сезонный");
    REQUIRE(plan.get_visit_count() == 10);
    REQUIRE(plan.get_base_price() == 5000.0);
    REQUIRE(plan.get_validity_days() == 30);
}

TEST_CASE("Subscription plan rejects invalid data", "[subscriptions]") {
    struct BadPlan {
        const char* name;
        int visits;
        double price;
        int days;
    };
    const BadPlan cases[] = {
        {"", 10, 5000.0, 30},        {"Сезонный", 0, 5000.0, 30},
        {"Сезонный", -1, 5000.0, 30}, {"Сезонный", 10, 0.0, 30},
        {"Сезонный", 10, -1.0, 30},   {"Сезонный", 10, 5000.0, 0},
        {"Сезонный", 10, 5000.0, -1},
    };
    for (const auto& item : cases) {
        CAPTURE(item.name, item.visits, item.price, item.days);
        REQUIRE_THROWS_AS(SubscriptionPlan(item.name, item.visits, item.price, item.days),
                          TheatreException);
    }
}

TEST_CASE("Subscription plan calculates price", "[subscriptions]") {
    SubscriptionPlan plan = make_plan();
    REQUIRE(plan.calculate_price(10) == Approx(5000.0));
    REQUIRE(plan.calculate_price(5) == Approx(2500.0));
    REQUIRE(plan.calculate_price(1) == Approx(500.0));
    REQUIRE_THROWS_AS(plan.calculate_price(0), TheatreException);
    REQUIRE_THROWS_AS(plan.calculate_price(-1), TheatreException);
    REQUIRE_THROWS_AS(plan.calculate_price(11), TheatreException);
}

TEST_CASE("Subscription plan checks validity", "[subscriptions]") {
    SubscriptionPlan plan = make_plan();
    REQUIRE(plan.is_valid_for(0));
    REQUIRE(plan.is_valid_for(30));
    REQUIRE_FALSE(plan.is_valid_for(31));
    REQUIRE_THROWS_AS(plan.is_valid_for(-1), TheatreException);
}

TEST_CASE("Subscription stores its data", "[subscriptions]") {
    SubscriptionPlan plan = make_plan();
    Subscription subscription(3, "Иванов", plan, 100);
    REQUIRE(subscription.get_subscription_id() == 3);
    REQUIRE(subscription.get_holder_name() == "Иванов");
    REQUIRE(subscription.get_plan().get_name() == "Сезонный");
    REQUIRE(subscription.get_visits_left() == 10);
    REQUIRE(subscription.get_purchased_day() == 100);
    REQUIRE(subscription.is_active());
    REQUIRE(subscription.has_visits());
}

TEST_CASE("Subscription rejects invalid data", "[subscriptions]") {
    SubscriptionPlan plan = make_plan();
    REQUIRE_THROWS_AS(Subscription(0, "Иванов", plan, 100), TheatreException);
    REQUIRE_THROWS_AS(Subscription(-1, "Иванов", plan, 100), TheatreException);
    REQUIRE_THROWS_AS(Subscription(3, "", plan, 100), TheatreException);
    REQUIRE_THROWS_AS(Subscription(3, "Иванов", plan, -1), TheatreException);
}

TEST_CASE("Subscription spends and restores visits", "[subscriptions]") {
    SubscriptionPlan plan = make_plan();
    Subscription subscription(3, "Иванов", plan, 100);

    SECTION("single visit") {
        subscription.use_visit();
        REQUIRE(subscription.get_visits_left() == 9);
        REQUIRE(subscription.has_visits());
    }
    SECTION("exhaustion") {
        for (int visit = 0; visit < 10; ++visit) {
            subscription.use_visit();
        }
        REQUIRE(subscription.get_visits_left() == 0);
        REQUIRE_FALSE(subscription.has_visits());
        REQUIRE_THROWS_AS(subscription.use_visit(), TheatreException);
    }
    SECTION("renew") {
        subscription.use_visit();
        subscription.use_visit();
        subscription.renew();
        REQUIRE(subscription.get_visits_left() == 10);
    }
}

TEST_CASE("Subscription can be deactivated", "[subscriptions]") {
    SubscriptionPlan plan = make_plan();
    Subscription subscription(3, "Иванов", plan, 100);
    subscription.deactivate();
    REQUIRE_FALSE(subscription.is_active());
    REQUIRE_THROWS_AS(subscription.deactivate(), TheatreException);
    REQUIRE_THROWS_AS(subscription.use_visit(), TheatreException);
    REQUIRE_THROWS_AS(subscription.renew(), TheatreException);
}

TEST_CASE("Subscription checks validity on a day", "[subscriptions]") {
    SubscriptionPlan plan = make_plan();
    Subscription subscription(3, "Иванов", plan, 100);
    REQUIRE(subscription.is_valid_on(100));
    REQUIRE(subscription.is_valid_on(130));
    REQUIRE_FALSE(subscription.is_valid_on(131));
    REQUIRE_FALSE(subscription.is_valid_on(99));
    REQUIRE_THROWS_AS(subscription.is_valid_on(-1), TheatreException);
    subscription.deactivate();
    REQUIRE_FALSE(subscription.is_valid_on(100));
}
