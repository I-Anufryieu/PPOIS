#include "catch.hpp"

#include "Actor.hpp"
#include "Director.hpp"
#include "LightingEngineer.hpp"
#include "Scenographer.hpp"
#include "SoundEngineer.hpp"
#include "TheatreException.hpp"

namespace {

Actor make_actor() {
    return Actor(10, "Ivan Petrov", 1990, "+375291112233", "ivan@example.com",
                 1200.0, 2015, "тенор", 8, 180);
}

Director make_director() {
    return Director(11, "Petr Sidorov", 1980, "+375291112244", "petr@example.com",
                    2000.0, 2005, "классика", 12);
}

Scenographer make_scenographer() {
    return Scenographer(12, "Anna Ivanova", 1985, "+375291112255", "anna@example.com",
                        1500.0, 2010, "декорации", 7);
}

SoundEngineer make_sound_engineer() {
    return SoundEngineer(13, "Oleg Smirnov", 1988, "+375291112266", "oleg@example.com",
                         1300.0, 2012, 3);
}

LightingEngineer make_lighting_engineer() {
    return LightingEngineer(14, "Maria Kuznetsova", 1992, "+375291112277",
                            "maria@example.com", 1250.0, 2014, 4);
}

}

TEST_CASE("Actor stores personal and role data", "[staff]") {
    Actor actor = make_actor();
    REQUIRE(actor.get_position() == "Актёр");
    REQUIRE(actor.get_voice_type() == "тенор");
    REQUIRE(actor.get_experience_years() == 8);
    REQUIRE(actor.get_height_cm() == 180);
    REQUIRE(actor.is_available());
    REQUIRE(actor.get_current_role().empty());
}

TEST_CASE("Actor rejects empty voice type", "[staff]") {
    REQUIRE_THROWS_AS(Actor(10, "Ivan Petrov", 1990, "+375291112233", "ivan@example.com",
                            1200.0, 2015, "", 8, 180),
                      TheatreException);
}

TEST_CASE("Actor rejects negative experience", "[staff]") {
    REQUIRE_THROWS_AS(Actor(10, "Ivan Petrov", 1990, "+375291112233", "ivan@example.com",
                            1200.0, 2015, "тенор", -1, 180),
                      TheatreException);
}

TEST_CASE("Actor rejects non-positive height", "[staff]") {
    REQUIRE_THROWS_AS(Actor(10, "Ivan Petrov", 1990, "+375291112233", "ivan@example.com",
                            1200.0, 2015, "тенор", 8, 0),
                      TheatreException);
}

TEST_CASE("Actor checks role suitability", "[staff]") {
    Actor actor = make_actor();
    REQUIRE(actor.can_play_role("Гамлет", 170));
    REQUIRE_FALSE(actor.can_play_role("Гамлет", 185));
}

TEST_CASE("Actor rejects empty role name", "[staff]") {
    Actor actor = make_actor();
    REQUIRE_THROWS_AS(actor.can_play_role("", 170), TheatreException);
}

TEST_CASE("Actor rejects non-positive minimum height", "[staff]") {
    Actor actor = make_actor();
    REQUIRE_THROWS_AS(actor.can_play_role("Гамлет", 0), TheatreException);
}

TEST_CASE("Actor takes and finishes a role", "[staff]") {
    Actor actor = make_actor();
    actor.take_role("Гамлет");
    REQUIRE_FALSE(actor.is_available());
    REQUIRE(actor.get_current_role() == "Гамлет");
    actor.finish_role();
    REQUIRE(actor.is_available());
    REQUIRE(actor.get_current_role().empty());
}

TEST_CASE("Actor cannot take a role twice", "[staff]") {
    Actor actor = make_actor();
    actor.take_role("Гамлет");
    REQUIRE_THROWS_AS(actor.take_role("Отелло"), TheatreException);
}

TEST_CASE("Actor rejects empty role when taking it", "[staff]") {
    Actor actor = make_actor();
    REQUIRE_THROWS_AS(actor.take_role(""), TheatreException);
}

TEST_CASE("Actor cannot finish a missing role", "[staff]") {
    Actor actor = make_actor();
    REQUIRE_THROWS_AS(actor.finish_role(), TheatreException);
}

TEST_CASE("Actor busy with a role cannot play another", "[staff]") {
    Actor actor = make_actor();
    actor.take_role("Гамлет");
    REQUIRE_FALSE(actor.can_play_role("Отелло", 170));
}

TEST_CASE("Actor gains experience", "[staff]") {
    Actor actor = make_actor();
    actor.add_experience(2);
    REQUIRE(actor.get_experience_years() == 10);
}

TEST_CASE("Actor rejects non-positive experience gain", "[staff]") {
    Actor actor = make_actor();
    REQUIRE_THROWS_AS(actor.add_experience(0), TheatreException);
}

TEST_CASE("Director stores production data", "[staff]") {
    Director director = make_director();
    REQUIRE(director.get_position() == "Режиссёр");
    REQUIRE(director.get_style() == "классика");
    REQUIRE(director.get_directed_performances() == 12);
    REQUIRE(director.is_available());
    REQUIRE(director.get_current_production().empty());
}

TEST_CASE("Director rejects empty style", "[staff]") {
    REQUIRE_THROWS_AS(Director(11, "Petr Sidorov", 1980, "+375291112244", "petr@example.com",
                               2000.0, 2005, "", 12),
                      TheatreException);
}

TEST_CASE("Director rejects negative performances", "[staff]") {
    REQUIRE_THROWS_AS(Director(11, "Petr Sidorov", 1980, "+375291112244", "petr@example.com",
                               2000.0, 2005, "классика", -1),
                      TheatreException);
}

TEST_CASE("Director compares styles", "[staff]") {
    Director director = make_director();
    REQUIRE(director.accepts_style("классика"));
    REQUIRE_FALSE(director.accepts_style("модерн"));
}

TEST_CASE("Director rejects empty style comparison", "[staff]") {
    Director director = make_director();
    REQUIRE_THROWS_AS(director.accepts_style(""), TheatreException);
}

TEST_CASE("Director starts and finishes production", "[staff]") {
    Director director = make_director();
    director.start_production("Гамлет");
    REQUIRE_FALSE(director.is_available());
    REQUIRE(director.get_current_production() == "Гамлет");
    director.finish_production();
    REQUIRE(director.is_available());
    REQUIRE(director.get_directed_performances() == 13);
    REQUIRE(director.get_current_production().empty());
}

TEST_CASE("Director rejects empty production title", "[staff]") {
    Director director = make_director();
    REQUIRE_THROWS_AS(director.start_production(""), TheatreException);
}

TEST_CASE("Director cannot start two productions", "[staff]") {
    Director director = make_director();
    director.start_production("Гамлет");
    REQUIRE_THROWS_AS(director.start_production("Отелло"), TheatreException);
}

TEST_CASE("Director cannot finish missing production", "[staff]") {
    Director director = make_director();
    REQUIRE_THROWS_AS(director.finish_production(), TheatreException);
}

TEST_CASE("Director changes style", "[staff]") {
    Director director = make_director();
    director.change_style("модерн");
    REQUIRE(director.get_style() == "модерн");
}

TEST_CASE("Director rejects empty new style", "[staff]") {
    Director director = make_director();
    REQUIRE_THROWS_AS(director.change_style(""), TheatreException);
}

TEST_CASE("Scenographer stores portfolio data", "[staff]") {
    Scenographer scenographer = make_scenographer();
    REQUIRE(scenographer.get_position() == "Художник");
    REQUIRE(scenographer.get_specialization() == "декорации");
    REQUIRE(scenographer.get_portfolio_size() == 7);
    REQUIRE(scenographer.is_available());
    REQUIRE(scenographer.get_current_project().empty());
}

TEST_CASE("Scenographer rejects empty specialization", "[staff]") {
    REQUIRE_THROWS_AS(Scenographer(12, "Anna Ivanova", 1985, "+375291112255",
                                   "anna@example.com", 1500.0, 2010, "", 7),
                      TheatreException);
}

TEST_CASE("Scenographer rejects negative portfolio", "[staff]") {
    REQUIRE_THROWS_AS(Scenographer(12, "Anna Ivanova", 1985, "+375291112255",
                                   "anna@example.com", 1500.0, 2010, "декорации", -1),
                      TheatreException);
}

TEST_CASE("Scenographer compares specializations", "[staff]") {
    Scenographer scenographer = make_scenographer();
    REQUIRE(scenographer.can_design("декорации"));
    REQUIRE_FALSE(scenographer.can_design("костюмы"));
}

TEST_CASE("Scenographer rejects empty specialization comparison", "[staff]") {
    Scenographer scenographer = make_scenographer();
    REQUIRE_THROWS_AS(scenographer.can_design(""), TheatreException);
}

TEST_CASE("Scenographer adds a work", "[staff]") {
    Scenographer scenographer = make_scenographer();
    scenographer.add_work("Гамлет");
    REQUIRE(scenographer.get_portfolio_size() == 8);
}

TEST_CASE("Scenographer rejects empty work title", "[staff]") {
    Scenographer scenographer = make_scenographer();
    REQUIRE_THROWS_AS(scenographer.add_work(""), TheatreException);
}

TEST_CASE("Scenographer starts and finishes project", "[staff]") {
    Scenographer scenographer = make_scenographer();
    scenographer.start_project("Гамлет");
    REQUIRE_FALSE(scenographer.is_available());
    REQUIRE(scenographer.get_current_project() == "Гамлет");
    scenographer.finish_project();
    REQUIRE(scenographer.is_available());
    REQUIRE(scenographer.get_current_project().empty());
}

TEST_CASE("Scenographer rejects empty project title", "[staff]") {
    Scenographer scenographer = make_scenographer();
    REQUIRE_THROWS_AS(scenographer.start_project(""), TheatreException);
}

TEST_CASE("Scenographer cannot start two projects", "[staff]") {
    Scenographer scenographer = make_scenographer();
    scenographer.start_project("Гамлет");
    REQUIRE_THROWS_AS(scenographer.start_project("Отелло"), TheatreException);
}

TEST_CASE("Scenographer cannot finish missing project", "[staff]") {
    Scenographer scenographer = make_scenographer();
    REQUIRE_THROWS_AS(scenographer.finish_project(), TheatreException);
}

TEST_CASE("SoundEngineer stores certification", "[staff]") {
    SoundEngineer engineer = make_sound_engineer();
    REQUIRE(engineer.get_position() == "Звукорежиссёр");
    REQUIRE(engineer.get_certification_level() == 3);
    REQUIRE(engineer.is_available());
    REQUIRE(engineer.get_current_session().empty());
}

TEST_CASE("SoundEngineer rejects low certification", "[staff]") {
    REQUIRE_THROWS_AS(SoundEngineer(13, "Oleg Smirnov", 1988, "+375291112266",
                                    "oleg@example.com", 1300.0, 2012, 0),
                      TheatreException);
}

TEST_CASE("SoundEngineer rejects high certification", "[staff]") {
    REQUIRE_THROWS_AS(SoundEngineer(13, "Oleg Smirnov", 1988, "+375291112266",
                                    "oleg@example.com", 1300.0, 2012, 6),
                      TheatreException);
}

TEST_CASE("SoundEngineer checks required level", "[staff]") {
    SoundEngineer engineer = make_sound_engineer();
    REQUIRE(engineer.can_handle(2));
    REQUIRE_FALSE(engineer.can_handle(4));
}

TEST_CASE("SoundEngineer rejects non-positive required level", "[staff]") {
    SoundEngineer engineer = make_sound_engineer();
    REQUIRE_THROWS_AS(engineer.can_handle(0), TheatreException);
}

TEST_CASE("SoundEngineer upgrades certification", "[staff]") {
    SoundEngineer engineer = make_sound_engineer();
    engineer.upgrade_certification();
    REQUIRE(engineer.get_certification_level() == 4);
}

TEST_CASE("SoundEngineer cannot upgrade beyond maximum", "[staff]") {
    SoundEngineer engineer(13, "Oleg Smirnov", 1988, "+375291112266", "oleg@example.com",
                           1300.0, 2012, 5);
    REQUIRE_THROWS_AS(engineer.upgrade_certification(), TheatreException);
}

TEST_CASE("SoundEngineer starts and finishes session", "[staff]") {
    SoundEngineer engineer = make_sound_engineer();
    engineer.start_session("Гамлет");
    REQUIRE_FALSE(engineer.is_available());
    REQUIRE(engineer.get_current_session() == "Гамлет");
    engineer.finish_session();
    REQUIRE(engineer.is_available());
    REQUIRE(engineer.get_current_session().empty());
}

TEST_CASE("SoundEngineer rejects empty session title", "[staff]") {
    SoundEngineer engineer = make_sound_engineer();
    REQUIRE_THROWS_AS(engineer.start_session(""), TheatreException);
}

TEST_CASE("SoundEngineer cannot start two sessions", "[staff]") {
    SoundEngineer engineer = make_sound_engineer();
    engineer.start_session("Гамлет");
    REQUIRE_THROWS_AS(engineer.start_session("Отелло"), TheatreException);
}

TEST_CASE("SoundEngineer cannot finish missing session", "[staff]") {
    SoundEngineer engineer = make_sound_engineer();
    REQUIRE_THROWS_AS(engineer.finish_session(), TheatreException);
}

TEST_CASE("LightingEngineer stores scheme data", "[staff]") {
    LightingEngineer engineer = make_lighting_engineer();
    REQUIRE(engineer.get_position() == "Художник по свету");
    REQUIRE(engineer.get_prepared_schemes() == 4);
    REQUIRE(engineer.is_available());
    REQUIRE(engineer.get_current_scheme().empty());
}

TEST_CASE("LightingEngineer rejects negative schemes", "[staff]") {
    REQUIRE_THROWS_AS(LightingEngineer(14, "Maria Kuznetsova", 1992, "+375291112277",
                                       "maria@example.com", 1250.0, 2014, -1),
                      TheatreException);
}

TEST_CASE("LightingEngineer checks scene support", "[staff]") {
    LightingEngineer engineer = make_lighting_engineer();
    REQUIRE(engineer.supports_scene(3));
    REQUIRE_FALSE(engineer.supports_scene(5));
}

TEST_CASE("LightingEngineer rejects non-positive required schemes", "[staff]") {
    LightingEngineer engineer = make_lighting_engineer();
    REQUIRE_THROWS_AS(engineer.supports_scene(0), TheatreException);
}

TEST_CASE("LightingEngineer adds a scheme", "[staff]") {
    LightingEngineer engineer = make_lighting_engineer();
    engineer.add_scheme();
    REQUIRE(engineer.get_prepared_schemes() == 5);
}

TEST_CASE("LightingEngineer prepares and releases scheme", "[staff]") {
    LightingEngineer engineer = make_lighting_engineer();
    engineer.prepare_scheme("вечерняя");
    REQUIRE_FALSE(engineer.is_available());
    REQUIRE(engineer.get_current_scheme() == "вечерняя");
    engineer.release_scheme();
    REQUIRE(engineer.is_available());
    REQUIRE(engineer.get_current_scheme().empty());
}

TEST_CASE("LightingEngineer rejects empty scheme name", "[staff]") {
    LightingEngineer engineer = make_lighting_engineer();
    REQUIRE_THROWS_AS(engineer.prepare_scheme(""), TheatreException);
}

TEST_CASE("LightingEngineer cannot prepare two schemes", "[staff]") {
    LightingEngineer engineer = make_lighting_engineer();
    engineer.prepare_scheme("вечерняя");
    REQUIRE_THROWS_AS(engineer.prepare_scheme("дневная"), TheatreException);
}

TEST_CASE("LightingEngineer cannot release missing scheme", "[staff]") {
    LightingEngineer engineer = make_lighting_engineer();
    REQUIRE_THROWS_AS(engineer.release_scheme(), TheatreException);
}
