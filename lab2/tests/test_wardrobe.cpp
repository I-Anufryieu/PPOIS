#include "catch.hpp"

#include "ClothingItem.hpp"
#include "Hanger.hpp"
#include "InvalidTokenStateException.hpp"
#include "LostItemClaim.hpp"
#include "NoAvailableTokensException.hpp"
#include "TheatreException.hpp"
#include "Token.hpp"
#include "TokenAlreadyIssuedException.hpp"
#include "TokenAlreadyLostException.hpp"
#include "Wardrobe.hpp"
#include "WardrobeAlreadyClosedException.hpp"
#include "WardrobeRecord.hpp"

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

TEST_CASE("WardrobeRecord stores its data", "[wardrobe]") {
    WardrobeRecord record(1, 2, 3, 4);
    REQUIRE(record.get_record_id() == 1);
    REQUIRE(record.get_item_id() == 2);
    REQUIRE(record.get_hanger_number() == 3);
    REQUIRE(record.get_token_number() == 4);
    REQUIRE(record.is_open());
    REQUIRE(record.matches_token(4));
    REQUIRE_FALSE(record.matches_token(5));
}

TEST_CASE("WardrobeRecord closes only once", "[wardrobe]") {
    WardrobeRecord record(1, 2, 3, 4);
    record.close_record();
    REQUIRE_FALSE(record.is_open());
    REQUIRE_THROWS_AS(record.close_record(), TheatreException);
}

TEST_CASE("WardrobeRecord rejects invalid data", "[wardrobe]") {
    struct BadRecord {
        int record_id;
        int item_id;
        int hanger_number;
        int token_number;
    };
    const BadRecord cases[] = {
        {0, 2, 3, 4},
        {1, 0, 3, 4},
        {1, 2, 0, 4},
        {1, 2, 3, 0},
    };
    for (const auto& current : cases) {
        CAPTURE(current.record_id, current.item_id, current.hanger_number, current.token_number);
        REQUIRE_THROWS_AS(WardrobeRecord(current.record_id, current.item_id,
                                         current.hanger_number, current.token_number),
                          TheatreException);
    }
}

TEST_CASE("LostItemClaim stores its data", "[wardrobe]") {
    LostItemClaim claim(1, "чёрный зонт", "Иван");
    REQUIRE(claim.get_claim_id() == 1);
    REQUIRE(claim.get_item_description() == "чёрный зонт");
    REQUIRE(claim.get_claimant_name() == "Иван");
    REQUIRE_FALSE(claim.is_resolved());
    REQUIRE(claim.matches_item("чёрный зонт"));
    REQUIRE_FALSE(claim.matches_item("пальто"));
}

TEST_CASE("LostItemClaim resolves and rejects only once", "[wardrobe]") {
    LostItemClaim resolved(1, "чёрный зонт", "Иван");
    resolved.resolve();
    REQUIRE(resolved.is_resolved());
    REQUIRE_THROWS_AS(resolved.resolve(), TheatreException);

    LostItemClaim rejected(2, "серое пальто", "Пётр");
    rejected.reject();
    REQUIRE(rejected.is_resolved());
    REQUIRE_THROWS_AS(rejected.reject(), TheatreException);
}

TEST_CASE("LostItemClaim rejects invalid data", "[wardrobe]") {
    struct BadClaim {
        int claim_id;
        const char* description;
        const char* claimant;
    };
    const BadClaim cases[] = {{0, "зонт", "Иван"}, {1, "", "Иван"}, {1, "зонт", ""}};
    for (const auto& current : cases) {
        CAPTURE(current.claim_id, current.description, current.claimant);
        REQUIRE_THROWS_AS(LostItemClaim(current.claim_id, current.description, current.claimant),
                          TheatreException);
    }
}

TEST_CASE("Wardrobe creates hangers and tokens", "[wardrobe]") {
    Wardrobe wardrobe("Гардероб", 2, 3);
    REQUIRE(wardrobe.get_name() == "Гардероб");
    REQUIRE(wardrobe.get_hangers().size() == 2);
    REQUIRE(wardrobe.get_tokens().size() == 3);
    REQUIRE(wardrobe.get_records().empty());
    REQUIRE(wardrobe.get_claims().empty());
    REQUIRE_FALSE(wardrobe.is_open());
    REQUIRE(wardrobe.count_stored() == 0);
    REQUIRE(wardrobe.get_hangers()[0].get_number() == 1);
    REQUIRE(wardrobe.get_tokens()[2].get_token_id() == 3);
    REQUIRE(wardrobe.get_tokens()[2].get_number() == 3);
}

TEST_CASE("Wardrobe opens and closes only once", "[wardrobe]") {
    Wardrobe wardrobe("Гардероб", 1, 1);
    REQUIRE_THROWS_AS(wardrobe.close(), TheatreException);

    wardrobe.open();
    REQUIRE(wardrobe.is_open());
    REQUIRE_THROWS_AS(wardrobe.open(), TheatreException);

    wardrobe.close();
    REQUIRE_FALSE(wardrobe.is_open());
}

TEST_CASE("Wardrobe accepts and returns items", "[wardrobe]") {
    Wardrobe wardrobe("Гардероб", 2, 2);
    wardrobe.open();

    WardrobeRecord record = wardrobe.accept_item(10, "чёрное пальто");
    REQUIRE(record.get_record_id() == 1);
    REQUIRE(record.get_item_id() == 10);
    REQUIRE(record.get_hanger_number() == 1);
    REQUIRE(record.get_token_number() == 1);
    REQUIRE(record.is_open());
    REQUIRE(wardrobe.count_stored() == 1);
    REQUIRE(wardrobe.get_records().size() == 1);
    REQUIRE_FALSE(wardrobe.get_hangers()[0].is_free());
    REQUIRE(wardrobe.get_tokens()[0].is_issued());

    REQUIRE_THROWS_AS(wardrobe.return_item(2), TheatreException);

    REQUIRE(wardrobe.return_item(1) == 10);
    REQUIRE(wardrobe.count_stored() == 0);
    REQUIRE(wardrobe.get_hangers()[0].is_free());
    REQUIRE_FALSE(wardrobe.get_tokens()[0].is_issued());
    REQUIRE_FALSE(wardrobe.get_records()[0].is_open());
    REQUIRE_THROWS_AS(wardrobe.return_item(1), TheatreException);
}

TEST_CASE("Wardrobe rejects invalid items", "[wardrobe]") {
    Wardrobe wardrobe("Гардероб", 1, 1);
    wardrobe.open();
    REQUIRE_THROWS_AS(wardrobe.accept_item(0, "пальто"), TheatreException);
    REQUIRE_THROWS_AS(wardrobe.accept_item(-1, "пальто"), TheatreException);
    REQUIRE_THROWS_AS(wardrobe.accept_item(1, ""), TheatreException);
    REQUIRE(wardrobe.count_stored() == 0);
    REQUIRE_FALSE(wardrobe.get_tokens()[0].is_issued());
}

TEST_CASE("Wardrobe requires open state", "[wardrobe]") {
    Wardrobe wardrobe("Гардероб", 1, 1);
    REQUIRE_THROWS_AS(wardrobe.accept_item(1, "пальто"), WardrobeAlreadyClosedException);
    REQUIRE_THROWS_AS(wardrobe.return_item(1), WardrobeAlreadyClosedException);
    REQUIRE_THROWS_AS(wardrobe.register_claim("зонт", "Иван"),
                      WardrobeAlreadyClosedException);

    wardrobe.open();
    wardrobe.accept_item(1, "пальто");
    wardrobe.close();
    REQUIRE_THROWS_AS(wardrobe.return_item(1), WardrobeAlreadyClosedException);
}

TEST_CASE("Wardrobe reports missing resources", "[wardrobe]") {
    Wardrobe no_hangers("Гардероб", 1, 2);
    no_hangers.open();
    no_hangers.accept_item(1, "пальто");
    REQUIRE_THROWS_AS(no_hangers.accept_item(2, "зонт"), TheatreException);
    REQUIRE_THROWS_AS(no_hangers.find_free_hanger(), TheatreException);

    Wardrobe no_tokens("Гардероб", 2, 1);
    no_tokens.open();
    no_tokens.accept_item(1, "пальто");
    REQUIRE_THROWS_AS(no_tokens.accept_item(2, "зонт"), NoAvailableTokensException);
    REQUIRE_THROWS_AS(no_tokens.issue_token(), NoAvailableTokensException);
    REQUIRE(no_tokens.count_stored() == 1);
}

TEST_CASE("Wardrobe finds free hanger and issues token", "[wardrobe]") {
    Wardrobe wardrobe("Гардероб", 2, 2);
    Hanger& hanger = wardrobe.find_free_hanger();
    REQUIRE(hanger.get_number() == 1);
    REQUIRE(hanger.is_free());

    Token& token = wardrobe.issue_token();
    REQUIRE(token.get_number() == 1);
    REQUIRE(token.is_issued());
}

TEST_CASE("Wardrobe registers and resolves claims", "[wardrobe]") {
    Wardrobe wardrobe("Гардероб", 1, 1);
    wardrobe.open();

    LostItemClaim claim = wardrobe.register_claim("чёрный зонт", "Иван");
    REQUIRE(claim.get_claim_id() == 1);
    REQUIRE(claim.get_item_description() == "чёрный зонт");
    REQUIRE(claim.get_claimant_name() == "Иван");
    REQUIRE_FALSE(claim.is_resolved());
    REQUIRE(wardrobe.get_claims().size() == 1);

    wardrobe.resolve_claim(1);
    REQUIRE(wardrobe.get_claims()[0].is_resolved());
    REQUIRE_THROWS_AS(wardrobe.resolve_claim(1), TheatreException);
    REQUIRE_THROWS_AS(wardrobe.resolve_claim(2), TheatreException);

    LostItemClaim second = wardrobe.register_claim("серое пальто", "Пётр");
    REQUIRE(second.get_claim_id() == 2);
}

TEST_CASE("Wardrobe rejects invalid claims", "[wardrobe]") {
    Wardrobe wardrobe("Гардероб", 1, 1);
    wardrobe.open();
    REQUIRE_THROWS_AS(wardrobe.register_claim("", "Иван"), TheatreException);
    REQUIRE_THROWS_AS(wardrobe.register_claim("зонт", ""), TheatreException);
    REQUIRE(wardrobe.get_claims().empty());
}

TEST_CASE("Wardrobe rejects invalid data", "[wardrobe]") {
    REQUIRE_THROWS_AS(Wardrobe("", 1, 1), TheatreException);
    REQUIRE_THROWS_AS(Wardrobe("Гардероб", 0, 1), TheatreException);
    REQUIRE_THROWS_AS(Wardrobe("Гардероб", -1, 1), TheatreException);
    REQUIRE_THROWS_AS(Wardrobe("Гардероб", 1, 0), TheatreException);
    REQUIRE_THROWS_AS(Wardrobe("Гардероб", 1, -1), TheatreException);
}
