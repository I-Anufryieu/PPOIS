#include "Book.hpp"

#include "Lab4Exceptions.hpp"

#include <ostream>
#include <tuple>
#include <utility>

Book::Book(std::string title, std::string author, int year, int pages)
    : title_(std::move(title)), author_(std::move(author)), year_(year), pages_(pages) {
    if (title_.empty()) {
        throw InvalidBookException("Название книги не может быть пустым");
    }
    if (author_.empty()) {
        throw InvalidBookException("Автор книги не может быть пустым");
    }
    if (year_ <= 0) {
        throw InvalidBookException("Год издания должен быть положительным");
    }
    if (pages_ <= 0) {
        throw InvalidBookException("Количество страниц должно быть положительным");
    }
}

const std::string& Book::title() const {
    return title_;
}

const std::string& Book::author() const {
    return author_;
}

int Book::year() const {
    return year_;
}

int Book::pages() const {
    return pages_;
}

bool Book::operator==(const Book& other) const {
    const auto current = std::tie(title_, author_, year_, pages_);
    const auto opposite = std::tie(other.title_, other.author_, other.year_, other.pages_);
    return current == opposite;
}

bool Book::operator!=(const Book& other) const {
    return !(*this == other);
}

bool Book::operator<(const Book& other) const {
    const auto current = std::tie(year_, author_, title_, pages_);
    const auto opposite = std::tie(other.year_, other.author_, other.title_, other.pages_);
    return current < opposite;
}

bool Book::operator>(const Book& other) const {
    return other < *this;
}

bool Book::operator<=(const Book& other) const {
    return !(other < *this);
}

bool Book::operator>=(const Book& other) const {
    return !(*this < other);
}

std::ostream& operator<<(std::ostream& stream, const Book& book) {
    stream << book.title() << " / " << book.author() << ", " << book.year()
           << ", " << book.pages() << " стр.";
    return stream;
}
