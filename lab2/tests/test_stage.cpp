#include "catch.hpp"

#include "Auditorium.hpp"
#include "Constants.hpp"
#include "Curtain.hpp"
#include "LightingEquipment.hpp"
#include "SeatNotFoundException.hpp"
#include "SoundEquipment.hpp"
#include "Stage.hpp"
#include "Stalls.hpp"
#include "TheatreException.hpp"

#include <memory>

TEST_CASE("Stage stores its dimensions", "[stage]") {
    Stage stage(12.5, 9.0, 6.0);
    REQUIRE(stage.get_width_m() == 12.5);
    REQUIRE(stage.get_depth_m() == 9.0);
    REQUIRE(stage.get_height_m() == 6.0);
    REQUIRE(stage.calculate_area() == 112.5);
}

TEST_CASE("Stage rejects invalid dimensions", "[stage]") {
    REQUIRE_THROWS_AS(Stage(0.0, 9.0, 6.0), TheatreException);
    REQUIRE_THROWS_AS(Stage(-1.0, 9.0, 6.0), TheatreException);
    REQUIRE_THROWS_AS(Stage(12.5, 0.0, 6.0), TheatreException);
    REQUIRE_THROWS_AS(Stage(12.5, -1.0, 6.0), TheatreException);
    REQUIRE_THROWS_AS(Stage(12.5, 9.0, 0.0), TheatreException);
    REQUIRE_THROWS_AS(Stage(12.5, 9.0, -1.0), TheatreException);
}

TEST_CASE("Stage checks scene dimensions", "[stage]") {
    Stage stage(12.5, 9.0, 6.0);
    REQUIRE(stage.can_host_scene(10.0, 8.0));
    REQUIRE(stage.can_host_scene(12.5, 9.0));
    REQUIRE_FALSE(stage.can_host_scene(13.0, 8.0));
    REQUIRE_FALSE(stage.can_host_scene(10.0, 9.5));
    REQUIRE_THROWS_AS(stage.can_host_scene(0.0, 8.0), TheatreException);
    REQUIRE_THROWS_AS(stage.can_host_scene(10.0, 0.0), TheatreException);
}

TEST_CASE("Stage rotates in both directions", "[stage]") {
    Stage stage(12.5, 9.0, 6.0);
    REQUIRE_FALSE(stage.is_rotating());
    stage.rotate();
    REQUIRE(stage.is_rotating());
    stage.rotate();
    REQUIRE_FALSE(stage.is_rotating());
}

TEST_CASE("Stage manages scenery", "[stage]") {
    Stage stage(12.5, 9.0, 6.0);
    REQUIRE(stage.get_current_scenery().empty());
    stage.set_scenery("Лес");
    REQUIRE(stage.get_current_scenery() == "Лес");
    stage.clear_scenery();
    REQUIRE(stage.get_current_scenery().empty());
    REQUIRE_THROWS_AS(stage.set_scenery(""), TheatreException);
    REQUIRE_THROWS_AS(stage.clear_scenery(), TheatreException);
}

TEST_CASE("Stage installs sound and lighting", "[stage]") {
    Stage stage(12.5, 9.0, 6.0);
    auto sound = std::make_shared<SoundEquipment>("Основной пульт", 100);
    auto lighting = std::make_shared<LightingEquipment>("Рампа", "белый");
    REQUIRE_FALSE(stage.get_sound());
    REQUIRE_FALSE(stage.get_lighting());
    stage.install_sound(sound);
    stage.install_lighting(lighting);
    REQUIRE(stage.get_sound() == sound);
    REQUIRE(stage.get_lighting() == lighting);
    REQUIRE_THROWS_AS(stage.install_sound(nullptr), TheatreException);
    REQUIRE_THROWS_AS(stage.install_lighting(nullptr), TheatreException);
}

TEST_CASE("Sound equipment turns on and off", "[stage]") {
    SoundEquipment sound("Пульт", 90);
    REQUIRE(sound.get_name() == "Пульт");
    REQUIRE(sound.get_max_volume_db() == 90);
    REQUIRE(sound.get_current_volume_db() == 0);
    REQUIRE_FALSE(sound.is_on());
    REQUIRE_FALSE(sound.is_working());
    sound.turn_on();
    REQUIRE(sound.is_on());
    REQUIRE_FALSE(sound.is_working());
    sound.set_volume(40);
    REQUIRE(sound.get_current_volume_db() == 40);
    REQUIRE(sound.is_working());
    sound.set_volume(0);
    REQUIRE_FALSE(sound.is_working());
    sound.turn_off();
    REQUIRE_FALSE(sound.is_on());
    REQUIRE_THROWS_AS(sound.turn_off(), TheatreException);
    sound.turn_on();
    REQUIRE_THROWS_AS(sound.turn_on(), TheatreException);
}

TEST_CASE("Sound equipment validates volume", "[stage]") {
    SoundEquipment sound("Пульт", 90);
    REQUIRE_THROWS_AS(sound.set_volume(-1), TheatreException);
    REQUIRE_THROWS_AS(sound.set_volume(91), TheatreException);
    REQUIRE_THROWS_AS(SoundEquipment("", 90), TheatreException);
    REQUIRE_THROWS_AS(SoundEquipment("Пульт", 0), TheatreException);
    REQUIRE_THROWS_AS(SoundEquipment("Пульт", -5), TheatreException);
}

TEST_CASE("Lighting equipment controls intensity and color", "[stage]") {
    LightingEquipment light("Рампа", "белый");
    REQUIRE(light.get_name() == "Рампа");
    REQUIRE(light.get_color() == "белый");
    REQUIRE(light.get_intensity_percent() == theatre::MIN_INTENSITY_PERCENT);
    REQUIRE_FALSE(light.is_on());
    light.turn_on();
    REQUIRE(light.is_on());
    REQUIRE(light.get_intensity_percent() == theatre::MAX_INTENSITY_PERCENT);
    light.set_intensity(40);
    REQUIRE(light.get_intensity_percent() == 40);
    light.change_color("синий");
    REQUIRE(light.get_color() == "синий");
    light.turn_off();
    REQUIRE_FALSE(light.is_on());
    REQUIRE(light.get_intensity_percent() == theatre::MIN_INTENSITY_PERCENT);
    REQUIRE_THROWS_AS(light.turn_off(), TheatreException);
    light.turn_on();
    REQUIRE_THROWS_AS(light.turn_on(), TheatreException);
}

TEST_CASE("Lighting equipment validates its parameters", "[stage]") {
    LightingEquipment light("Рампа", "белый");
    REQUIRE_THROWS_AS(light.set_intensity(-1), TheatreException);
    REQUIRE_THROWS_AS(light.set_intensity(101), TheatreException);
    REQUIRE_THROWS_AS(light.change_color(""), TheatreException);
    REQUIRE_THROWS_AS(LightingEquipment("", "белый"), TheatreException);
    REQUIRE_THROWS_AS(LightingEquipment("Рампа", ""), TheatreException);
}

TEST_CASE("Curtain opens and closes", "[stage]") {
    Curtain curtain("красный", 30);
    REQUIRE(curtain.get_color() == "красный");
    REQUIRE(curtain.get_opening_seconds() == 30);
    REQUIRE_FALSE(curtain.is_open());
    curtain.open();
    REQUIRE(curtain.is_open());
    REQUIRE_THROWS_AS(curtain.open(), TheatreException);
    curtain.close();
    REQUIRE_FALSE(curtain.is_open());
    REQUIRE_THROWS_AS(curtain.close(), TheatreException);
}

TEST_CASE("Curtain toggles and changes color", "[stage]") {
    Curtain curtain("красный", 30);
    curtain.toggle();
    REQUIRE(curtain.is_open());
    curtain.toggle();
    REQUIRE_FALSE(curtain.is_open());
    curtain.change_color("бордовый");
    REQUIRE(curtain.get_color() == "бордовый");
    REQUIRE_THROWS_AS(curtain.change_color(""), TheatreException);
    REQUIRE_THROWS_AS(Curtain("", 30), TheatreException);
    REQUIRE_THROWS_AS(Curtain("красный", 0), TheatreException);
    REQUIRE_THROWS_AS(Curtain("красный", -1), TheatreException);
}

TEST_CASE("Auditorium manages its zones", "[auditorium_hall]") {
    auto stage = std::make_shared<Stage>(12.0, 8.0, 6.0);
    Auditorium hall("Большой зал", stage);
    REQUIRE(hall.get_name() == "Большой зал");
    REQUIRE(hall.get_stage() == stage);
    REQUIRE(hall.get_zones().empty());
    REQUIRE(hall.total_capacity() == 0);
    REQUIRE(hall.count_available_seats() == 0);
    REQUIRE_FALSE(hall.is_sold_out());
    auto stalls = std::make_shared<Stalls>(2, 3);
    hall.add_zone(stalls);
    REQUIRE(hall.get_zones().size() == 1);
    REQUIRE(hall.total_capacity() == 6);
    REQUIRE(hall.count_available_seats() == 6);
    REQUIRE_FALSE(hall.is_sold_out());
    REQUIRE(hall.find_zone("Партер") == stalls);
    REQUIRE_THROWS_AS(hall.find_zone("Балкон"), TheatreException);
    REQUIRE_THROWS_AS(hall.add_zone(nullptr), TheatreException);
    REQUIRE_THROWS_AS(hall.add_zone(std::make_shared<Stalls>(1, 1)), TheatreException);
}

TEST_CASE("Auditorium reserves seats and detects sold out", "[auditorium_hall]") {
    auto stage = std::make_shared<Stage>(10.0, 10.0, 5.0);
    Auditorium hall("Малый зал", stage);
    hall.add_zone(std::make_shared<Stalls>(1, 2));
    hall.reserve_seat("Партер", 1, 1);
    REQUIRE(hall.count_available_seats() == 1);
    REQUIRE_FALSE(hall.is_sold_out());
    hall.reserve_seat("Партер", 1, 2);
    REQUIRE(hall.count_available_seats() == 0);
    REQUIRE(hall.is_sold_out());
    REQUIRE_THROWS_AS(hall.reserve_seat("Партер", 1, 3), SeatNotFoundException);
    REQUIRE_THROWS_AS(hall.reserve_seat("Балкон", 1, 1), TheatreException);
}

TEST_CASE("Auditorium rejects invalid construction", "[auditorium_hall]") {
    auto stage = std::make_shared<Stage>(10.0, 10.0, 5.0);
    REQUIRE_THROWS_AS(Auditorium("", stage), TheatreException);
    REQUIRE_THROWS_AS(Auditorium("Зал", nullptr), TheatreException);
}
