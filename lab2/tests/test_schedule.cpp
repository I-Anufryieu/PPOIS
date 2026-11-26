#include "catch.hpp"

#include "Constants.hpp"
#include "Poster.hpp"
#include "Rehearsal.hpp"
#include "Schedule.hpp"
#include "ScheduleConflictException.hpp"
#include "SeatAlreadySoldException.hpp"
#include "ShowSession.hpp"
#include "TheatreException.hpp"

namespace {

Rehearsal make_rehearsal(int day, int start_hour, int duration_minutes) {
    return Rehearsal("Репетиция", day, start_hour, duration_minutes);
}

ShowSession make_session(int day, int start_hour, int capacity) {
    return ShowSession("Гамлет", day, start_hour, capacity);
}

}

TEST_CASE("Rehearsal stores its data", "[schedule]") {
    Rehearsal rehearsal = make_rehearsal(3, 10, 90);
    REQUIRE(rehearsal.get_title() == "Репетиция");
    REQUIRE(rehearsal.get_day() == 3);
    REQUIRE(rehearsal.get_start_hour() == 10);
    REQUIRE(rehearsal.get_duration_minutes() == 90);
    REQUIRE_FALSE(rehearsal.is_confirmed());
}

TEST_CASE("Rehearsal confirms and cancels", "[schedule]") {
    Rehearsal rehearsal = make_rehearsal(3, 10, 90);
    rehearsal.confirm();
    REQUIRE(rehearsal.is_confirmed());
    REQUIRE_THROWS_AS(rehearsal.confirm(), TheatreException);
    rehearsal.cancel();
    REQUIRE_FALSE(rehearsal.is_confirmed());
    REQUIRE_THROWS_AS(rehearsal.cancel(), TheatreException);
}

TEST_CASE("Rehearsal detects overlapping intervals", "[schedule]") {
    Rehearsal base = make_rehearsal(1, 10, 60);
    REQUIRE(base.overlaps(make_rehearsal(1, 10, 30)));
    REQUIRE(base.overlaps(make_rehearsal(1, 10, 60)));
    REQUIRE(base.overlaps(make_rehearsal(1, 9, 90)));
    REQUIRE(base.overlaps(make_rehearsal(1, 10, 120)));
    REQUIRE_FALSE(base.overlaps(make_rehearsal(1, 11, 30)));
    REQUIRE_FALSE(base.overlaps(make_rehearsal(1, 9, 60)));
    REQUIRE_FALSE(base.overlaps(make_rehearsal(2, 10, 60)));
}

TEST_CASE("Rehearsal reschedules", "[schedule]") {
    Rehearsal rehearsal = make_rehearsal(3, 10, 90);
    rehearsal.reschedule(5, 14);
    REQUIRE(rehearsal.get_day() == 5);
    REQUIRE(rehearsal.get_start_hour() == 14);

    struct BadSlot {
        int day;
        int hour;
    };
    const BadSlot cases[] = {{0, 10}, {-1, 10}, {1, -1}, {1, 24}};
    for (const auto& item : cases) {
        CAPTURE(item.day, item.hour);
        REQUIRE_THROWS_AS(rehearsal.reschedule(item.day, item.hour), TheatreException);
    }
    REQUIRE(rehearsal.get_day() == 5);
    REQUIRE(rehearsal.get_start_hour() == 14);
}

TEST_CASE("Rehearsal rejects invalid data", "[schedule]") {
    struct BadRehearsal {
        const char* title;
        int day;
        int hour;
        int duration;
    };
    const BadRehearsal cases[] = {
        {"", 1, 10, 60},   {"Репетиция", 0, 10, 60},  {"Репетиция", -1, 10, 60},
        {"Репетиция", 1, -1, 60}, {"Репетиция", 1, 24, 60}, {"Репетиция", 1, 10, 0},
        {"Репетиция", 1, 10, -1},
    };
    for (const auto& item : cases) {
        CAPTURE(item.title, item.day, item.hour, item.duration);
        REQUIRE_THROWS_AS(Rehearsal(item.title, item.day, item.hour, item.duration),
                          TheatreException);
    }
}

TEST_CASE("Schedule aggregates rehearsals and sessions", "[schedule]") {
    Schedule schedule;
    REQUIRE(schedule.get_rehearsals().empty());
    REQUIRE(schedule.get_sessions().empty());
    REQUIRE(schedule.count_on_day(1) == 0);

    schedule.add_rehearsal(make_rehearsal(1, 10, 60));
    schedule.add_rehearsal(make_rehearsal(1, 12, 30));
    schedule.add_session(make_session(1, 18, 20));
    REQUIRE(schedule.get_rehearsals().size() == 2);
    REQUIRE(schedule.get_sessions().size() == 1);
    REQUIRE(schedule.get_rehearsals()[0].get_title() == "Репетиция");
    REQUIRE(schedule.get_sessions()[0].get_performance_title() == "Гамлет");
    REQUIRE(schedule.count_on_day(1) == 3);
    REQUIRE(schedule.count_on_day(2) == 0);
}

TEST_CASE("Schedule rejects conflicting rehearsals", "[schedule]") {
    Schedule schedule;
    schedule.add_rehearsal(make_rehearsal(1, 10, 60));
    REQUIRE(schedule.has_conflict(make_rehearsal(1, 10, 30)));
    REQUIRE_THROWS_AS(schedule.add_rehearsal(make_rehearsal(1, 10, 30)),
                      ScheduleConflictException);
    REQUIRE_FALSE(schedule.has_conflict(make_rehearsal(1, 11, 30)));
    REQUIRE_FALSE(schedule.has_conflict(make_rehearsal(2, 10, 60)));
    schedule.add_rehearsal(make_rehearsal(1, 11, 30));
    REQUIRE(schedule.get_rehearsals().size() == 2);
}

TEST_CASE("Schedule removes rehearsals by index", "[schedule]") {
    Schedule schedule;
    schedule.add_rehearsal(make_rehearsal(1, 10, 60));
    schedule.add_rehearsal(make_rehearsal(1, 11, 30));
    schedule.remove_rehearsal(0);
    REQUIRE(schedule.get_rehearsals().size() == 1);
    REQUIRE(schedule.get_rehearsals()[0].get_start_hour() == 11);
    REQUIRE_THROWS_AS(schedule.remove_rehearsal(-1), TheatreException);
    REQUIRE_THROWS_AS(schedule.remove_rehearsal(1), TheatreException);
    schedule.add_rehearsal(make_rehearsal(1, 10, 60));
    REQUIRE(schedule.get_rehearsals().size() == 2);
}

TEST_CASE("Schedule rejects coinciding sessions", "[schedule]") {
    Schedule schedule;
    schedule.add_session(make_session(1, 18, 20));
    REQUIRE_THROWS_AS(schedule.add_session(make_session(1, 18, 10)),
                      ScheduleConflictException);
    schedule.add_session(make_session(2, 18, 20));
    schedule.add_session(make_session(1, 20, 20));
    REQUIRE(schedule.get_sessions().size() == 3);
}

TEST_CASE("ShowSession stores its data", "[schedule]") {
    ShowSession session = make_session(3, 19, 50);
    REQUIRE(session.get_performance_title() == "Гамлет");
    REQUIRE(session.get_day() == 3);
    REQUIRE(session.get_start_hour() == 19);
    REQUIRE(session.get_sold_tickets() == 0);
    REQUIRE(session.get_capacity() == 50);
    REQUIRE_FALSE(session.is_started());
    REQUIRE_FALSE(session.is_sold_out());
}

TEST_CASE("ShowSession sells tickets until sold out", "[schedule]") {
    ShowSession session = make_session(3, 19, 2);
    session.sell_ticket();
    REQUIRE(session.get_sold_tickets() == 1);
    REQUIRE_FALSE(session.is_sold_out());
    session.sell_ticket();
    REQUIRE(session.is_sold_out());
    REQUIRE_THROWS_AS(session.sell_ticket(), SeatAlreadySoldException);
}

TEST_CASE("ShowSession starts and finishes", "[schedule]") {
    ShowSession session = make_session(3, 19, 2);
    session.start();
    REQUIRE(session.is_started());
    REQUIRE_THROWS_AS(session.start(), TheatreException);
    REQUIRE_THROWS_AS(session.sell_ticket(), TheatreException);
    session.finish();
    REQUIRE_FALSE(session.is_started());
    REQUIRE_THROWS_AS(session.finish(), TheatreException);
    session.sell_ticket();
    REQUIRE(session.get_sold_tickets() == 1);
}

TEST_CASE("ShowSession rejects invalid data", "[schedule]") {
    struct BadSession {
        const char* title;
        int day;
        int hour;
        int capacity;
    };
    const BadSession cases[] = {
        {"", 1, 10, 10},  {"Гамлет", 0, 10, 10},  {"Гамлет", -1, 10, 10},
        {"Гамлет", 1, -1, 10}, {"Гамлет", 1, 24, 10}, {"Гамлет", 1, 10, 0},
        {"Гамлет", 1, 10, -1},
    };
    for (const auto& item : cases) {
        CAPTURE(item.title, item.day, item.hour, item.capacity);
        REQUIRE_THROWS_AS(ShowSession(item.title, item.day, item.hour, item.capacity),
                          TheatreException);
    }
}

TEST_CASE("Poster stores its data", "[schedule]") {
    Poster poster("Афиша сезона", "2026/2027");
    REQUIRE(poster.get_title() == "Афиша сезона");
    REQUIRE(poster.get_season() == "2026/2027");
    REQUIRE(poster.get_entries().empty());
    REQUIRE_FALSE(poster.is_published());
}

TEST_CASE("Poster adds and removes entries", "[schedule]") {
    Poster poster("Афиша сезона", "2026/2027");
    poster.add_entry("Гамлет");
    poster.add_entry("Ревизор");
    REQUIRE(poster.get_entries().size() == 2);
    REQUIRE(poster.get_entries()[1] == "Ревизор");
    poster.remove_entry(0);
    REQUIRE(poster.get_entries().size() == 1);
    REQUIRE(poster.get_entries()[0] == "Ревизор");
    REQUIRE_THROWS_AS(poster.remove_entry(-1), TheatreException);
    REQUIRE_THROWS_AS(poster.remove_entry(1), TheatreException);
    REQUIRE_THROWS_AS(poster.add_entry(""), TheatreException);
}

TEST_CASE("Poster publishes and unpublishes", "[schedule]") {
    Poster poster("Афиша сезона", "2026/2027");
    poster.publish();
    REQUIRE(poster.is_published());
    REQUIRE_THROWS_AS(poster.publish(), TheatreException);
    poster.unpublish();
    REQUIRE_FALSE(poster.is_published());
    REQUIRE_THROWS_AS(poster.unpublish(), TheatreException);
}

TEST_CASE("Poster rejects empty title and season", "[schedule]") {
    REQUIRE_THROWS_AS(Poster("", "2026/2027"), TheatreException);
    REQUIRE_THROWS_AS(Poster("Афиша сезона", ""), TheatreException);
}
