#pragma once

#include "Act.hpp"
#include "Genre.hpp"

#include <string>
#include <vector>

class Play {
public:
    Play(std::string title, std::string author, const Genre& genre);
    ~Play() = default;

    void add_act(Act act);
    int count_scenes() const;
    int total_duration() const;
    Act& find_act(int number);

    const std::string& get_title() const;
    const std::string& get_author() const;
    const Genre& get_genre() const;
    const std::vector<Act>& get_acts() const;

private:
    std::string title_;
    std::string author_;
    Genre genre_;
    std::vector<Act> acts_;
};
