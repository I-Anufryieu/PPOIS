#include "catch.hpp"

#include "Act.hpp"
#include "Actor.hpp"
#include "ActorUnavailableException.hpp"
#include "Cast.hpp"
#include "Constants.hpp"
#include "Director.hpp"
#include "Genre.hpp"
#include "Performance.hpp"
#include "Play.hpp"
#include "Role.hpp"
#include "Scene.hpp"
#include "TheatreException.hpp"

#include <string>
#include <utility>

namespace {

Actor make_actor(int height_cm, std::string voice_type) {
    return Actor(10, "Ivan Petrov", 1990, "+375291112233", "ivan@example.com", 1200.0, 2015,
                 std::move(voice_type), 8, height_cm);
}

Director make_director() {
    return Director(11, "Petr Sidorov", 1980, "+375291112244", "petr@example.com", 2000.0, 2005,
                    "классика", 12);
}

Role make_role(const std::string& name, int min_height_cm, const std::string& voice_type,
               bool is_lead) {
    return Role(name, min_height_cm, voice_type, is_lead);
}

Play make_play() {
    Genre genre("Трагедия", "Печальная пьеса");
    Play play("Гамлет", "Шекспир", genre);
    Act first(1, "Первое действие");
    first.add_scene(Scene(1, "Площадь", 40, "Замок"));
    first.add_scene(Scene(2, "Покои", 50, "Замок"));
    play.add_act(std::move(first));
    return play;
}

Cast make_full_cast() {
    Cast cast("Гамлет");
    cast.add_role(make_role("Гамлет", 175, "баритон", true));
    cast.add_role(make_role("Офелия", 160, "сопрано", false));
    cast.assign_actor(0, 10);
    cast.assign_actor(1, 11);
    return cast;
}

}

TEST_CASE("Role stores its data", "[casting]") {
    Role lead = make_role("Гамлет", 175, "баритон", true);
    REQUIRE(lead.get_name() == "Гамлет");
    REQUIRE(lead.get_min_height_cm() == 175);
    REQUIRE(lead.get_required_voice_type() == "баритон");
    REQUIRE(lead.is_lead());
    REQUIRE(lead.describe() == "Главная роль «Гамлет»: рост от 175 см, голос баритон");

    Role second = make_role("Офелия", 160, "сопрано", false);
    REQUIRE_FALSE(second.is_lead());
    REQUIRE(second.describe() == "Роль «Офелия»: рост от 160 см, голос сопрано");
}

TEST_CASE("Role checks actor suitability", "[casting]") {
    Role role = make_role("Гамлет", 175, "тенор", true);
    REQUIRE(role.is_suitable_for(make_actor(175, "тенор")));
    REQUIRE(role.is_suitable_for(make_actor(180, "тенор")));
    REQUIRE_FALSE(role.is_suitable_for(make_actor(174, "тенор")));
    REQUIRE_FALSE(role.is_suitable_for(make_actor(180, "баритон")));
}

TEST_CASE("Role rejects invalid data", "[casting]") {
    struct BadRole {
        const char* name;
        int min_height_cm;
        const char* voice_type;
    };
    const BadRole cases[] = {
        {"", 175, "тенор"},
        {"Гамлет", 0, "тенор"},
        {"Гамлет", -1, "тенор"},
        {"Гамлет", 175, ""},
    };
    for (const auto& item : cases) {
        CAPTURE(item.name, item.min_height_cm, item.voice_type);
        REQUIRE_THROWS_AS(Role(item.name, item.min_height_cm, item.voice_type, true),
                          TheatreException);
    }
}

TEST_CASE("Cast stores roles", "[casting]") {
    Cast cast("Гамлет");
    REQUIRE(cast.get_performance_title() == "Гамлет");
    REQUIRE(cast.get_roles().empty());
    REQUIRE(cast.get_assigned_actor_ids().empty());
    REQUIRE(cast.count_assigned() == 0);
    REQUIRE_FALSE(cast.is_complete());

    cast.add_role(make_role("Гамлет", 175, "баритон", true));
    cast.add_role(make_role("Офелия", 160, "сопрано", false));
    REQUIRE(cast.get_roles().size() == 2);
    REQUIRE(cast.get_roles()[1].get_name() == "Офелия");
    REQUIRE(cast.get_assigned_actor_ids().size() == 2);
    REQUIRE(cast.get_assigned_actor_ids()[0] == theatre::UNASSIGNED_ACTOR_ID);
    REQUIRE(cast.get_assigned_actor_ids()[1] == theatre::UNASSIGNED_ACTOR_ID);
    REQUIRE_FALSE(cast.is_complete());
    REQUIRE_THROWS_AS(Cast(""), TheatreException);
}

TEST_CASE("Cast assigns, finds and unassigns actors", "[casting]") {
    Cast cast("Гамлет");
    cast.add_role(make_role("Гамлет", 175, "баритон", true));
    cast.add_role(make_role("Офелия", 160, "сопрано", false));
    cast.assign_actor(0, 10);
    REQUIRE(cast.find_actor(0) == 10);
    REQUIRE(cast.count_assigned() == 1);
    cast.unassign_actor(0);
    REQUIRE(cast.count_assigned() == 0);
    REQUIRE_THROWS_AS(cast.find_actor(0), TheatreException);
    REQUIRE_THROWS_AS(cast.unassign_actor(0), TheatreException);
}

TEST_CASE("Cast rejects invalid assignments", "[casting]") {
    Cast cast = make_full_cast();
    const int bad_indices[] = {-1, 2};
    for (int index : bad_indices) {
        CAPTURE(index);
        REQUIRE_THROWS_AS(cast.assign_actor(index, 20), TheatreException);
        REQUIRE_THROWS_AS(cast.unassign_actor(index), TheatreException);
        REQUIRE_THROWS_AS(cast.find_actor(index), TheatreException);
    }

    const int bad_actor_ids[] = {0, -1};
    for (int actor_id : bad_actor_ids) {
        CAPTURE(actor_id);
        REQUIRE_THROWS_AS(cast.assign_actor(0, actor_id), TheatreException);
    }

    REQUIRE_THROWS_AS(cast.assign_actor(0, 20), TheatreException);

    Cast partial("Гамлет");
    partial.add_role(make_role("Гамлет", 175, "баритон", true));
    partial.add_role(make_role("Офелия", 160, "сопрано", false));
    partial.assign_actor(0, 10);
    REQUIRE_THROWS_AS(partial.assign_actor(1, 10), ActorUnavailableException);
}

TEST_CASE("Cast detects a complete line-up", "[casting]") {
    Cast cast = make_full_cast();
    REQUIRE(cast.count_assigned() == 2);
    REQUIRE(cast.is_complete());
    cast.unassign_actor(1);
    REQUIRE_FALSE(cast.is_complete());
}

TEST_CASE("Performance stores its data", "[casting]") {
    Performance performance("Гамлет", make_play(), make_full_cast(), make_director(), true);
    REQUIRE(performance.get_title() == "Гамлет");
    REQUIRE(performance.get_play().get_title() == "Гамлет");
    REQUIRE(performance.get_cast().get_performance_title() == "Гамлет");
    REQUIRE(performance.get_director().get_full_name() == "Petr Sidorov");
    REQUIRE(performance.is_premiere());
    REQUIRE_FALSE(performance.is_scheduled());
    REQUIRE(performance.get_scheduled_day() == 0);
    REQUIRE(performance.get_scheduled_hour() == 0);
    REQUIRE_FALSE(performance.is_cancelled());
    REQUIRE(performance.is_ready());
    REQUIRE(performance.total_duration() == 90);
}

TEST_CASE("Performance is not ready without a full cast", "[casting]") {
    Cast cast("Гамлет");
    cast.add_role(make_role("Гамлет", 175, "баритон", true));
    Performance performance("Гамлет", make_play(), cast, make_director(), false);
    REQUIRE_FALSE(performance.is_ready());
    REQUIRE_THROWS_AS(performance.schedule(1, 12), TheatreException);
    REQUIRE_FALSE(performance.is_scheduled());
}

TEST_CASE("Performance schedules a show", "[casting]") {
    Performance performance("Гамлет", make_play(), make_full_cast(), make_director(), true);
    performance.schedule(5, 19);
    REQUIRE(performance.is_scheduled());
    REQUIRE(performance.get_scheduled_day() == 5);
    REQUIRE(performance.get_scheduled_hour() == 19);

    performance.schedule(1, theatre::MIN_START_HOUR);
    REQUIRE(performance.get_scheduled_hour() == theatre::MIN_START_HOUR);
    performance.schedule(1, theatre::MAX_START_HOUR);
    REQUIRE(performance.get_scheduled_hour() == theatre::MAX_START_HOUR);
}

TEST_CASE("Performance rejects invalid schedule", "[casting]") {
    Performance performance("Гамлет", make_play(), make_full_cast(), make_director(), true);
    struct BadSchedule {
        int day;
        int hour;
    };
    const BadSchedule cases[] = {{0, 12}, {-1, 12}, {1, -1}, {1, 24}};
    for (const auto& item : cases) {
        CAPTURE(item.day, item.hour);
        REQUIRE_THROWS_AS(performance.schedule(item.day, item.hour), TheatreException);
    }
    REQUIRE_FALSE(performance.is_scheduled());
}

TEST_CASE("Performance cancels a show", "[casting]") {
    Performance performance("Гамлет", make_play(), make_full_cast(), make_director(), false);
    performance.schedule(3, 18);
    performance.cancel();
    REQUIRE(performance.is_cancelled());
    REQUIRE_FALSE(performance.is_scheduled());
    REQUIRE_FALSE(performance.is_ready());
    REQUIRE(performance.get_scheduled_day() == 0);
    REQUIRE(performance.get_scheduled_hour() == 0);
    REQUIRE_THROWS_AS(performance.cancel(), TheatreException);
    REQUIRE_THROWS_AS(performance.schedule(4, 18), TheatreException);
}

TEST_CASE("Performance rejects empty title", "[casting]") {
    REQUIRE_THROWS_AS(Performance("", make_play(), make_full_cast(), make_director(), false),
                      TheatreException);
}
