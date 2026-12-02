#pragma once

#include <string>

class Genre {
public:
    Genre(std::string name, std::string description);
    ~Genre() = default;

    bool matches(const std::string& name) const;
    void change_description(const std::string& text);

    const std::string& get_name() const;
    const std::string& get_description() const;

private:
    std::string name_;
    std::string description_;
};
