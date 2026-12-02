#include "catch.hpp"

#include "Act.hpp"
#include "Constants.hpp"
#include "Genre.hpp"
#include "Play.hpp"
#include "Scene.hpp"
#include "TheatreException.hpp"

namespace {

Genre make_genre() {
    return Genre("Комедия", "Смешная пьеса");
}

Scene make_scene(int number, int duration) {
    return Scene(number, "Сцена", duration, "Лес");
}

Act make_act(int number) {
    return Act(number, "Действие");
}

}

TEST_CASE("Genre stores its data", "[repertoire]") {
    Genre genre = make_genre();
    REQUIRE(genre.get_name() == "Комедия");
    REQUIRE(genre.get_description() == "Смешная пьеса");
    REQUIRE(genre.matches("Комедия"));
    REQUIRE_FALSE(genre.matches("Драма"));
}

TEST_CASE("Genre changes description", "[repertoire]") {
    Genre genre = make_genre();
    genre.change_description("Пьеса с юмором");
    REQUIRE(genre.get_description() == "Пьеса с юмором");
    REQUIRE_THROWS_AS(genre.change_description(""), TheatreException);
    REQUIRE_THROWS_AS(Genre("", "Смешная пьеса"), TheatreException);
    REQUIRE_THROWS_AS(Genre("Комедия", ""), TheatreException);
}

TEST_CASE("Scene stores its data", "[repertoire]") {
    Scene scene = make_scene(2, 45);
    REQUIRE(scene.get_number() == 2);
    REQUIRE(scene.get_title() == "Сцена");
    REQUIRE(scene.get_duration_minutes() == 45);
    REQUIRE(scene.get_required_scenery() == "Лес");
    REQUIRE(scene.matches_scenery("Лес"));
    REQUIRE_FALSE(scene.matches_scenery("Замок"));
}

TEST_CASE("Scene changes duration", "[repertoire]") {
    Scene scene = make_scene(2, 45);
    scene.change_duration(25);
    REQUIRE(scene.get_duration_minutes() == 25);
    REQUIRE_THROWS_AS(scene.change_duration(0), TheatreException);
    REQUIRE_THROWS_AS(scene.change_duration(-1), TheatreException);
}

TEST_CASE("Scene detects long scenes", "[repertoire]") {
    REQUIRE_FALSE(make_scene(1, theatre::LONG_SCENE_MINUTES - 1).is_long());
    REQUIRE(make_scene(1, theatre::LONG_SCENE_MINUTES).is_long());
    REQUIRE(make_scene(1, theatre::LONG_SCENE_MINUTES + 1).is_long());
}

TEST_CASE("Scene rejects invalid data", "[repertoire]") {
    struct BadScene {
        int number;
        const char* title;
        int duration;
        const char* scenery;
    };
    const BadScene cases[] = {
        {0, "Сцена", 30, "Лес"},   {-1, "Сцена", 30, "Лес"},
        {1, "", 30, "Лес"},        {1, "Сцена", 0, "Лес"},
        {1, "Сцена", -1, "Лес"},   {1, "Сцена", 30, ""},
    };
    for (const auto& item : cases) {
        CAPTURE(item.number, item.title, item.duration, item.scenery);
        REQUIRE_THROWS_AS(Scene(item.number, item.title, item.duration, item.scenery),
                          TheatreException);
    }
}

TEST_CASE("Act stores scenes and duration", "[repertoire]") {
    Act act = make_act(1);
    REQUIRE(act.get_number() == 1);
    REQUIRE(act.get_title() == "Действие");
    REQUIRE(act.get_scenes().empty());
    REQUIRE(act.total_duration() == 0);
    act.add_scene(make_scene(1, 20));
    act.add_scene(make_scene(2, 40));
    REQUIRE(act.get_scenes().size() == 2);
    REQUIRE(act.total_duration() == 60);
}

TEST_CASE("Act finds scenes", "[repertoire]") {
    Act act = make_act(1);
    act.add_scene(make_scene(1, 20));
    act.add_scene(make_scene(2, 40));
    REQUIRE(act.find_scene(2).get_duration_minutes() == 40);
    act.find_scene(2).change_duration(50);
    REQUIRE(act.total_duration() == 70);
    REQUIRE_THROWS_AS(act.find_scene(3), TheatreException);
}

TEST_CASE("Act rejects duplicates and invalid data", "[repertoire]") {
    Act act = make_act(1);
    act.add_scene(make_scene(1, 20));
    REQUIRE_THROWS_AS(act.add_scene(make_scene(1, 30)), TheatreException);
    REQUIRE_THROWS_AS(make_act(0), TheatreException);
    REQUIRE_THROWS_AS(make_act(-1), TheatreException);
    REQUIRE_THROWS_AS(Act(1, ""), TheatreException);
}

TEST_CASE("Play stores its data", "[repertoire]") {
    Genre genre = make_genre();
    Play play("Ревизор", "Гоголь", genre);
    REQUIRE(play.get_title() == "Ревизор");
    REQUIRE(play.get_author() == "Гоголь");
    REQUIRE(play.get_genre().get_name() == "Комедия");
    REQUIRE(play.get_acts().empty());
    REQUIRE(play.count_scenes() == 0);
    REQUIRE(play.total_duration() == 0);
}

TEST_CASE("Play aggregates acts and scenes", "[repertoire]") {
    Genre genre = make_genre();
    Play play("Ревизор", "Гоголь", genre);
    Act first = make_act(1);
    first.add_scene(make_scene(1, 20));
    first.add_scene(make_scene(2, 40));
    Act second = make_act(2);
    second.add_scene(make_scene(1, 30));
    play.add_act(first);
    play.add_act(second);
    REQUIRE(play.get_acts().size() == 2);
    REQUIRE(play.count_scenes() == 3);
    REQUIRE(play.total_duration() == 90);
}

TEST_CASE("Play finds acts", "[repertoire]") {
    Genre genre = make_genre();
    Play play("Ревизор", "Гоголь", genre);
    play.add_act(make_act(1));
    REQUIRE(play.find_act(1).get_number() == 1);
    REQUIRE_THROWS_AS(play.find_act(2), TheatreException);
}

TEST_CASE("Play rejects duplicates and invalid data", "[repertoire]") {
    Genre genre = make_genre();
    Play play("Ревизор", "Гоголь", genre);
    play.add_act(make_act(1));
    REQUIRE_THROWS_AS(play.add_act(make_act(1)), TheatreException);
    REQUIRE_THROWS_AS(Play("", "Гоголь", genre), TheatreException);
    REQUIRE_THROWS_AS(Play("Ревизор", "", genre), TheatreException);
}
