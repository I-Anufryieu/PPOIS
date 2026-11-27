#include "catch.hpp"

#include "ClothingItem.hpp"
#include "Hanger.hpp"
#include "InvalidTokenStateException.hpp"
#include "TheatreException.hpp"
#include "Token.hpp"
#include "TokenAlreadyIssuedException.hpp"
#include "TokenAlreadyLostException.hpp"

#include <string>

namespace {

ClothingItem make_item(int item_id, ClothingType type, const char* description) {
    return ClothingItem(item_id, type, description);
}

}

TEST_CASE("ClothingItem stores its data", "[wardrobe]") {
    ClothingItem item = make_item(1, ClothingType::Coat, "чёрное пальто");
    REQUIRE(item.get_item_id() == 1);
    REQUIRE(item.get_type() == ClothingType::Coat);
    REQUIRE(item.get_description() == "чёрное пальто");
    REQUIRE_FALSE(item.is_stored());
}

TEST_CASE("ClothingItem stores and returns to owner", "[wardrobe]") {
    ClothingItem item = make_item(1, ClothingType::Coat, "чёрное пальто");
    item.store();
    REQUIRE(item.is_stored());
    REQUIRE_THROWS_AS(item.store(), TheatreException);
    item.return_to_owner();
    REQUIRE_FALSE(item.is_stored());
    REQUIRE_THROWS_AS(item.return_to_owner(), TheatreException);
}

TEST_CASE("ClothingItem describes and matches types", "[wardrobe]") {
    struct TypeCase {
        ClothingType type;
        const char* name;
    };
    const TypeCase cases[] = {
        {ClothingType::Coat, "Пальто"},
        {ClothingType::Jacket, "Куртка"},
        {ClothingType::Umbrella, "Зонт"},
        {ClothingType::Hat, "Шляпа"},
        {ClothingType::Bag, "Сумка"},
        {ClothingType::Other, "Другое"},
    };
    for (const auto& current : cases) {
        CAPTURE(current.name);
        ClothingItem item = make_item(1, current.type, "описание");
        REQUIRE(item.describe() == std::string(current.name) + ": описание");
        REQUIRE(item.matches_type(current.type));
        REQUIRE_FALSE(item.matches_type(current.type == ClothingType::Coat ? ClothingType::Bag
                                                                            : ClothingType::Coat));
    }
}

TEST_CASE("ClothingItem rejects invalid data", "[wardrobe]") {
    struct BadItem {
        int item_id;
        const char* description;
    };
    const BadItem cases[] = {{0, "пальто"}, {-1, "пальто"}, {1, ""}};
    for (const auto& current : cases) {
        CAPTURE(current.item_id, current.description);
        REQUIRE_THROWS_AS(make_item(current.item_id, ClothingType::Coat, current.description),
                          TheatreException);
    }
}

TEST_CASE("Hanger stores its data", "[wardrobe]") {
    Hanger hanger(3);
    REQUIRE(hanger.get_number() == 3);
    REQUIRE_FALSE(hanger.is_occupied());
    REQUIRE(hanger.get_item_id() == 0);
    REQUIRE(hanger.is_free());
}

TEST_CASE("Hanger hangs and frees items", "[wardrobe]") {
    Hanger hanger(1);
    hanger.hang(7);
    REQUIRE(hanger.is_occupied());
    REQUIRE_FALSE(hanger.is_free());
    REQUIRE(hanger.get_item_id() == 7);
    REQUIRE_THROWS_AS(hanger.hang(8), TheatreException);
    hanger.free();
    REQUIRE(hanger.is_free());
    REQUIRE(hanger.get_item_id() == 0);
    REQUIRE_THROWS_AS(hanger.free(), TheatreException);
}

TEST_CASE("Hanger rejects invalid data", "[wardrobe]") {
    REQUIRE_THROWS_AS(Hanger(0), TheatreException);
    REQUIRE_THROWS_AS(Hanger(-1), TheatreException);

    Hanger hanger(1);
    REQUIRE_THROWS_AS(hanger.hang(0), TheatreException);
    REQUIRE_THROWS_AS(hanger.hang(-1), TheatreException);
    REQUIRE(hanger.is_free());
}

TEST_CASE("Token stores its data", "[wardrobe]") {
    Token token(1, 10);
    REQUIRE(token.get_token_id() == 1);
    REQUIRE(token.get_number() == 10);
    REQUIRE_FALSE(token.is_issued());
    REQUIRE_FALSE(token.is_lost());
}

TEST_CASE("Token issues and returns", "[wardrobe]") {
    Token token(1, 10);
    REQUIRE_THROWS_AS(token.return_token(), InvalidTokenStateException);

    token.issue();
    REQUIRE(token.is_issued());
    REQUIRE_THROWS_AS(token.issue(), TokenAlreadyIssuedException);

    token.return_token();
    REQUIRE_FALSE(token.is_issued());
}

TEST_CASE("Token marks issued token lost", "[wardrobe]") {
    Token token(1, 10);
    token.issue();
    token.mark_lost();
    REQUIRE(token.is_lost());
    REQUIRE(token.is_issued());
    REQUIRE_THROWS_AS(token.mark_lost(), TokenAlreadyLostException);
    REQUIRE_THROWS_AS(token.issue(), InvalidTokenStateException);
    REQUIRE_THROWS_AS(token.return_token(), InvalidTokenStateException);
}

TEST_CASE("Token cannot be lost before issue", "[wardrobe]") {
    Token token(1, 10);
    REQUIRE_THROWS_AS(token.mark_lost(), InvalidTokenStateException);
    REQUIRE_FALSE(token.is_lost());
}

TEST_CASE("Token rejects invalid data", "[wardrobe]") {
    struct BadToken {
        int token_id;
        int number;
    };
    const BadToken cases[] = {{0, 1}, {-1, 1}, {1, 0}, {1, -1}};
    for (const auto& current : cases) {
        CAPTURE(current.token_id, current.number);
        REQUIRE_THROWS_AS(Token(current.token_id, current.number), TheatreException);
    }
}
