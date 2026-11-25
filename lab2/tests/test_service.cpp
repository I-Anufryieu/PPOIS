#include "catch.hpp"

#include "Actor.hpp"
#include "Administrator.hpp"
#include "CostumeDesigner.hpp"
#include "Director.hpp"
#include "MakeupArtist.hpp"
#include "TheatreException.hpp"
#include "Troupe.hpp"
#include "Usher.hpp"

#include <memory>

namespace {

MakeupArtist make_makeup_artist() {
    return MakeupArtist(20, "Elena Orlova", 1987, "+375291112288", "elena@example.com",
                        1100.0, 2013, "грим", 15);
}

CostumeDesigner make_costume_designer() {
    return CostumeDesigner(21, "Vera Sokolova", 1983, "+375291112299", "vera@example.com",
                           1400.0, 2009, "исторический", 9);
}

Administrator make_administrator() {
    return Administrator(22, "Nikolai Volkov", 1979, "+375291112300", "nikolai@example.com",
                         1800.0, 2003, 3);
}

Usher make_usher() {
    return Usher(23, "Svetlana Morozova", 1995, "+375291112311", "svetlana@example.com",
                 900.0, 2018, "партер", 120);
}

std::shared_ptr<Actor> make_shared_actor(int employee_id, int height_cm) {
    return std::make_shared<Actor>(employee_id, "Ivan Petrov", 1990, "+375291112233",
                                   "ivan@example.com", 1200.0, 2015, "тенор", 8, height_cm);
}

std::shared_ptr<Director> make_shared_director() {
    return std::make_shared<Director>(30, "Petr Sidorov", 1980, "+375291112244",
                                      "petr@example.com", 2000.0, 2005, "классика", 12);
}

Troupe make_troupe() {
    return Troupe("Основная труппа", 2);
}

}

TEST_CASE("MakeupArtist stores work data", "[service]") {
    MakeupArtist artist = make_makeup_artist();
    REQUIRE(artist.get_position() == "Гримёр");
    REQUIRE(artist.get_specialization() == "грим");
    REQUIRE(artist.get_completed_makeups() == 15);
    REQUIRE(artist.is_available());
    REQUIRE(artist.get_current_actor().empty());
}

TEST_CASE("MakeupArtist rejects empty specialization", "[service]") {
    REQUIRE_THROWS_AS(MakeupArtist(20, "Elena Orlova", 1987, "+375291112288",
                                   "elena@example.com", 1100.0, 2013, "", 15),
                      TheatreException);
}

TEST_CASE("MakeupArtist rejects negative makeups", "[service]") {
    REQUIRE_THROWS_AS(MakeupArtist(20, "Elena Orlova", 1987, "+375291112288",
                                   "elena@example.com", 1100.0, 2013, "грим", -1),
                      TheatreException);
}

TEST_CASE("MakeupArtist compares specializations", "[service]") {
    MakeupArtist artist = make_makeup_artist();
    REQUIRE(artist.can_makeup("грим"));
    REQUIRE_FALSE(artist.can_makeup("пластический грим"));
}

TEST_CASE("MakeupArtist rejects empty specialization comparison", "[service]") {
    MakeupArtist artist = make_makeup_artist();
    REQUIRE_THROWS_AS(artist.can_makeup(""), TheatreException);
}

TEST_CASE("MakeupArtist starts and finishes makeup", "[service]") {
    MakeupArtist artist = make_makeup_artist();
    artist.start_makeup("Иван Петров");
    REQUIRE_FALSE(artist.is_available());
    REQUIRE(artist.get_current_actor() == "Иван Петров");
    artist.finish_makeup();
    REQUIRE(artist.is_available());
    REQUIRE(artist.get_current_actor().empty());
    REQUIRE(artist.get_completed_makeups() == 16);
}

TEST_CASE("MakeupArtist rejects empty actor name", "[service]") {
    MakeupArtist artist = make_makeup_artist();
    REQUIRE_THROWS_AS(artist.start_makeup(""), TheatreException);
}

TEST_CASE("MakeupArtist cannot start two makeups", "[service]") {
    MakeupArtist artist = make_makeup_artist();
    artist.start_makeup("Иван Петров");
    REQUIRE_THROWS_AS(artist.start_makeup("Пётр Сидоров"), TheatreException);
}

TEST_CASE("MakeupArtist cannot finish missing makeup", "[service]") {
    MakeupArtist artist = make_makeup_artist();
    REQUIRE_THROWS_AS(artist.finish_makeup(), TheatreException);
}

TEST_CASE("MakeupArtist changes specialization", "[service]") {
    MakeupArtist artist = make_makeup_artist();
    artist.change_specialization("пластический грим");
    REQUIRE(artist.get_specialization() == "пластический грим");
}

TEST_CASE("MakeupArtist rejects empty new specialization", "[service]") {
    MakeupArtist artist = make_makeup_artist();
    REQUIRE_THROWS_AS(artist.change_specialization(""), TheatreException);
}

TEST_CASE("CostumeDesigner stores work data", "[service]") {
    CostumeDesigner designer = make_costume_designer();
    REQUIRE(designer.get_position() == "Художник по костюмам");
    REQUIRE(designer.get_style() == "исторический");
    REQUIRE(designer.get_created_costumes() == 9);
    REQUIRE(designer.is_available());
    REQUIRE(designer.get_current_performance().empty());
}

TEST_CASE("CostumeDesigner rejects empty style", "[service]") {
    REQUIRE_THROWS_AS(CostumeDesigner(21, "Vera Sokolova", 1983, "+375291112299",
                                      "vera@example.com", 1400.0, 2009, "", 9),
                      TheatreException);
}

TEST_CASE("CostumeDesigner rejects negative costumes", "[service]") {
    REQUIRE_THROWS_AS(CostumeDesigner(21, "Vera Sokolova", 1983, "+375291112299",
                                      "vera@example.com", 1400.0, 2009, "исторический", -1),
                      TheatreException);
}

TEST_CASE("CostumeDesigner compares styles", "[service]") {
    CostumeDesigner designer = make_costume_designer();
    REQUIRE(designer.matches_style("исторический"));
    REQUIRE_FALSE(designer.matches_style("современный"));
}

TEST_CASE("CostumeDesigner rejects empty style comparison", "[service]") {
    CostumeDesigner designer = make_costume_designer();
    REQUIRE_THROWS_AS(designer.matches_style(""), TheatreException);
}

TEST_CASE("CostumeDesigner starts and finishes costume", "[service]") {
    CostumeDesigner designer = make_costume_designer();
    designer.start_costume("Гамлет");
    REQUIRE_FALSE(designer.is_available());
    REQUIRE(designer.get_current_performance() == "Гамлет");
    designer.finish_costume();
    REQUIRE(designer.is_available());
    REQUIRE(designer.get_current_performance().empty());
    REQUIRE(designer.get_created_costumes() == 10);
}

TEST_CASE("CostumeDesigner rejects empty performance title", "[service]") {
    CostumeDesigner designer = make_costume_designer();
    REQUIRE_THROWS_AS(designer.start_costume(""), TheatreException);
}

TEST_CASE("CostumeDesigner cannot start two costumes", "[service]") {
    CostumeDesigner designer = make_costume_designer();
    designer.start_costume("Гамлет");
    REQUIRE_THROWS_AS(designer.start_costume("Отелло"), TheatreException);
}

TEST_CASE("CostumeDesigner cannot finish missing costume", "[service]") {
    CostumeDesigner designer = make_costume_designer();
    REQUIRE_THROWS_AS(designer.finish_costume(), TheatreException);
}

TEST_CASE("CostumeDesigner changes style", "[service]") {
    CostumeDesigner designer = make_costume_designer();
    designer.change_style("современный");
    REQUIRE(designer.get_style() == "современный");
}

TEST_CASE("CostumeDesigner rejects empty new style", "[service]") {
    CostumeDesigner designer = make_costume_designer();
    REQUIRE_THROWS_AS(designer.change_style(""), TheatreException);
}

TEST_CASE("Administrator stores work data", "[service]") {
    Administrator administrator = make_administrator();
    REQUIRE(administrator.get_position() == "Администратор");
    REQUIRE(administrator.get_managed_halls() == 3);
    REQUIRE(administrator.is_available());
    REQUIRE(administrator.get_current_task().empty());
}

TEST_CASE("Administrator rejects negative halls", "[service]") {
    REQUIRE_THROWS_AS(Administrator(22, "Nikolai Volkov", 1979, "+375291112300",
                                    "nikolai@example.com", 1800.0, 2003, -1),
                      TheatreException);
}

TEST_CASE("Administrator checks hall capacity", "[service]") {
    Administrator administrator = make_administrator();
    REQUIRE(administrator.can_manage_halls(2));
    REQUIRE_FALSE(administrator.can_manage_halls(4));
}

TEST_CASE("Administrator rejects non-positive required halls", "[service]") {
    Administrator administrator = make_administrator();
    REQUIRE_THROWS_AS(administrator.can_manage_halls(0), TheatreException);
}

TEST_CASE("Administrator assigns and completes task", "[service]") {
    Administrator administrator = make_administrator();
    administrator.assign_task("Открыть зал");
    REQUIRE_FALSE(administrator.is_available());
    REQUIRE(administrator.get_current_task() == "Открыть зал");
    administrator.complete_task();
    REQUIRE(administrator.is_available());
    REQUIRE(administrator.get_current_task().empty());
}

TEST_CASE("Administrator rejects empty task", "[service]") {
    Administrator administrator = make_administrator();
    REQUIRE_THROWS_AS(administrator.assign_task(""), TheatreException);
}

TEST_CASE("Administrator cannot assign two tasks", "[service]") {
    Administrator administrator = make_administrator();
    administrator.assign_task("Открыть зал");
    REQUIRE_THROWS_AS(administrator.assign_task("Закрыть зал"), TheatreException);
}

TEST_CASE("Administrator cannot complete missing task", "[service]") {
    Administrator administrator = make_administrator();
    REQUIRE_THROWS_AS(administrator.complete_task(), TheatreException);
}

TEST_CASE("Administrator adds a hall", "[service]") {
    Administrator administrator = make_administrator();
    administrator.add_hall();
    REQUIRE(administrator.get_managed_halls() == 4);
}

TEST_CASE("Usher stores work data", "[service]") {
    Usher usher = make_usher();
    REQUIRE(usher.get_position() == "Билетёр");
    REQUIRE(usher.get_section() == "партер");
    REQUIRE(usher.get_checked_tickets() == 120);
    REQUIRE_FALSE(usher.is_on_duty());
}

TEST_CASE("Usher rejects empty section", "[service]") {
    REQUIRE_THROWS_AS(Usher(23, "Svetlana Morozova", 1995, "+375291112311",
                            "svetlana@example.com", 900.0, 2018, "", 120),
                      TheatreException);
}

TEST_CASE("Usher rejects negative checked tickets", "[service]") {
    REQUIRE_THROWS_AS(Usher(23, "Svetlana Morozova", 1995, "+375291112311",
                            "svetlana@example.com", 900.0, 2018, "партер", -1),
                      TheatreException);
}

TEST_CASE("Usher manages duty", "[service]") {
    Usher usher = make_usher();
    usher.start_duty();
    REQUIRE(usher.is_on_duty());
    usher.end_duty();
    REQUIRE_FALSE(usher.is_on_duty());
}

TEST_CASE("Usher cannot start duty twice", "[service]") {
    Usher usher = make_usher();
    usher.start_duty();
    REQUIRE_THROWS_AS(usher.start_duty(), TheatreException);
}

TEST_CASE("Usher cannot end missing duty", "[service]") {
    Usher usher = make_usher();
    REQUIRE_THROWS_AS(usher.end_duty(), TheatreException);
}

TEST_CASE("Usher compares sections", "[service]") {
    Usher usher = make_usher();
    REQUIRE(usher.can_check_ticket("партер"));
    REQUIRE_FALSE(usher.can_check_ticket("балкон"));
}

TEST_CASE("Usher rejects empty section comparison", "[service]") {
    Usher usher = make_usher();
    REQUIRE_THROWS_AS(usher.can_check_ticket(""), TheatreException);
}

TEST_CASE("Usher checks a ticket on duty", "[service]") {
    Usher usher = make_usher();
    usher.start_duty();
    usher.check_ticket();
    REQUIRE(usher.get_checked_tickets() == 121);
}

TEST_CASE("Usher cannot check a ticket off duty", "[service]") {
    Usher usher = make_usher();
    REQUIRE_THROWS_AS(usher.check_ticket(), TheatreException);
}

TEST_CASE("Troupe stores troupe data", "[service]") {
    Troupe troupe = make_troupe();
    REQUIRE(troupe.get_name() == "Основная труппа");
    REQUIRE(troupe.get_max_size() == 2);
    REQUIRE(troupe.get_actor_count() == 0);
    REQUIRE_FALSE(troupe.is_full());
    REQUIRE(troupe.get_director() == nullptr);
}

TEST_CASE("Troupe rejects empty name", "[service]") {
    REQUIRE_THROWS_AS(Troupe("", 2), TheatreException);
}

TEST_CASE("Troupe rejects non-positive size", "[service]") {
    REQUIRE_THROWS_AS(Troupe("Основная труппа", 0), TheatreException);
}

TEST_CASE("Troupe adds an actor", "[service]") {
    Troupe troupe = make_troupe();
    auto actor = make_shared_actor(10, 180);
    troupe.add_actor(actor);
    REQUIRE(troupe.get_actor_count() == 1);
    REQUIRE(troupe.has_actor(10));
    REQUIRE(troupe.get_actors().size() == 1);
}

TEST_CASE("Troupe rejects a null actor", "[service]") {
    Troupe troupe = make_troupe();
    REQUIRE_THROWS_AS(troupe.add_actor(nullptr), TheatreException);
}

TEST_CASE("Troupe rejects a duplicate actor", "[service]") {
    Troupe troupe = make_troupe();
    troupe.add_actor(make_shared_actor(10, 180));
    REQUIRE_THROWS_AS(troupe.add_actor(make_shared_actor(10, 175)), TheatreException);
}

TEST_CASE("Troupe rejects an actor when full", "[service]") {
    Troupe troupe("Малая труппа", 1);
    troupe.add_actor(make_shared_actor(10, 180));
    REQUIRE(troupe.is_full());
    REQUIRE_THROWS_AS(troupe.add_actor(make_shared_actor(11, 175)), TheatreException);
}

TEST_CASE("Troupe removes an actor", "[service]") {
    Troupe troupe = make_troupe();
    troupe.add_actor(make_shared_actor(10, 180));
    troupe.remove_actor(10);
    REQUIRE(troupe.get_actor_count() == 0);
    REQUIRE_FALSE(troupe.has_actor(10));
}

TEST_CASE("Troupe rejects removing a missing actor", "[service]") {
    Troupe troupe = make_troupe();
    REQUIRE_THROWS_AS(troupe.remove_actor(10), TheatreException);
}

TEST_CASE("Troupe sets a director", "[service]") {
    Troupe troupe = make_troupe();
    auto director = make_shared_director();
    troupe.set_director(director);
    REQUIRE(troupe.get_director() == director);
}

TEST_CASE("Troupe rejects a null director", "[service]") {
    Troupe troupe = make_troupe();
    REQUIRE_THROWS_AS(troupe.set_director(nullptr), TheatreException);
}

TEST_CASE("Troupe finds an actor for a role", "[service]") {
    Troupe troupe = make_troupe();
    auto actor = make_shared_actor(10, 180);
    troupe.add_actor(actor);
    REQUIRE(troupe.find_actor_for_role("Гамлет", 170) == actor);
}

TEST_CASE("Troupe rejects a role when all actors are busy", "[service]") {
    Troupe troupe = make_troupe();
    auto actor = make_shared_actor(10, 180);
    actor->take_role("Гамлет");
    troupe.add_actor(actor);
    REQUIRE_THROWS_AS(troupe.find_actor_for_role("Отелло", 170), TheatreException);
}

TEST_CASE("Troupe rejects a role when actors are too short", "[service]") {
    Troupe troupe = make_troupe();
    troupe.add_actor(make_shared_actor(10, 170));
    REQUIRE_THROWS_AS(troupe.find_actor_for_role("Гамлет", 185), TheatreException);
}
