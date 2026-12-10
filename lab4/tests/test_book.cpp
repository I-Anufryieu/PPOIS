#include "catch.hpp"

#include "Book.hpp"
#include "CocktailSort.hpp"
#include "Lab4Exceptions.hpp"
#include "StrandSort.hpp"

#include <sstream>
#include <string>
#include <vector>

namespace {

const Book kMaster{"Мастер и Маргарита", "Михаил Булгаков", 1967, 480};
const Book kCrime{"Преступление и наказание", "Фёдор Достоевский", 1866, 671};
const Book kWar{"Война и мир", "Лев Толстой", 1869, 1225};
const Book kOnegin{"Евгений Онегин", "Александр Пушкин", 1833, 224};
const Book kFathers{"Отцы и дети", "Иван Тургенев", 1862, 288};

}

TEST_CASE("Book stores its fields", "[model][book]") {
    REQUIRE(kMaster.title() == "Мастер и Маргарита");
    REQUIRE(kMaster.author() == "Михаил Булгаков");
    REQUIRE(kMaster.year() == 1967);
    REQUIRE(kMaster.pages() == 480);
}

TEST_CASE("Book rejects invalid fields", "[model][book][exceptions]") {
    REQUIRE_THROWS_AS(Book("", "Автор", 2000, 100), InvalidBookException);
    REQUIRE_THROWS_AS(Book("Книга", "", 2000, 100), InvalidBookException);
    REQUIRE_THROWS_AS(Book("Книга", "Автор", 0, 100), InvalidBookException);
    REQUIRE_THROWS_AS(Book("Книга", "Автор", -1, 100), InvalidBookException);
    REQUIRE_THROWS_AS(Book("Книга", "Автор", 2000, 0), InvalidBookException);
    REQUIRE_THROWS_AS(Book("Книга", "Автор", 2000, -1), InvalidBookException);
}

TEST_CASE("Book comparisons take all fields into account", "[model][book]") {
    const Book same{"Книга", "Автор", 2000, 100};

    REQUIRE(kMaster == kMaster);
    REQUIRE_FALSE(kMaster != kMaster);
    REQUIRE(kMaster != kWar);

    REQUIRE(Book{"Книга", "Автор", 2000, 100} == same);
    REQUIRE(Book{"Книга", "Автор", 2001, 100} != same);
}

TEST_CASE("Book orders by year, author, title and pages", "[model][book]") {
    const Book base{"Альфа", "Автор", 2000, 100};

    REQUIRE(Book{"Альфа", "Автор", 1999, 100} < base);
    REQUIRE(Book{"Альфа", "Автор", 2001, 100} > base);
    REQUIRE(Book{"Альфа", "Бета", 2000, 100} > base);
    REQUIRE(Book{"Бета", "Автор", 2000, 100} > base);
    REQUIRE(Book{"Альфа", "Автор", 2000, 200} > base);

    REQUIRE(base <= base);
    REQUIRE(base >= base);
    REQUIRE_FALSE(base < base);
    REQUIRE_FALSE(base > base);
}

TEST_CASE("Book is printed in a readable form", "[model][book]") {
    std::ostringstream stream;

    stream << kMaster;

    REQUIRE(stream.str() == "Мастер и Маргарита / Михаил Булгаков, 1967, 480 стр.");
}

TEST_CASE("Cocktail sort orders books by natural order", "[model][book][cocktail]") {
    std::vector<Book> books{kMaster, kCrime, kWar, kOnegin, kFathers};

    cocktail_sort(books);

    REQUIRE(books == std::vector<Book>{kOnegin, kFathers, kCrime, kWar, kMaster});
}

TEST_CASE("Strand sort orders books with a custom comparator", "[model][book][strand]") {
    std::vector<Book> books{kMaster, kCrime, kWar, kOnegin, kFathers};

    strand_sort(books, [](const Book& left, const Book& right) {
        return left.pages() > right.pages();
    });

    REQUIRE(books == std::vector<Book>{kWar, kCrime, kMaster, kFathers, kOnegin});
}
