#pragma once

#include <string>

class Scene {
public:
    Scene(int number, std::string title, int duration_minutes, std::string required_scenery);
    ~Scene() = default;

    void change_duration(int minutes);
    bool matches_scenery(const std::string& scenery) const;
    bool is_long() const;

    int get_number() const;
    const std::string& get_title() const;
    int get_duration_minutes() const;
    const std::string& get_required_scenery() const;

private:
    int number_;
    std::string title_;
    int duration_minutes_;
    std::string required_scenery_;
};
