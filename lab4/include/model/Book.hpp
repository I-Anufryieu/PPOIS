#pragma once

#include <iosfwd>
#include <string>

class Book {
public:
    Book(std::string title, std::string author, int year, int pages);

    const std::string& title() const;
    const std::string& author() const;
    int year() const;
    int pages() const;

    bool operator==(const Book& other) const;
    bool operator!=(const Book& other) const;
    bool operator<(const Book& other) const;
    bool operator>(const Book& other) const;
    bool operator<=(const Book& other) const;
    bool operator>=(const Book& other) const;

private:
    std::string title_;
    std::string author_;
    int year_;
    int pages_;
};

std::ostream& operator<<(std::ostream& stream, const Book& book);
