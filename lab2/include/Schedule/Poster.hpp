#pragma once

#include <string>
#include <vector>

class Poster {
public:
    Poster(std::string title, std::string season);
    ~Poster() = default;

    void add_entry(std::string text);
    void remove_entry(int index);
    void publish();
    void unpublish();

    const std::string& get_title() const;
    const std::string& get_season() const;
    const std::vector<std::string>& get_entries() const;
    bool is_published() const;

private:
    std::string title_;
    std::string season_;
    std::vector<std::string> entries_;
    bool is_published_ = false;
};
