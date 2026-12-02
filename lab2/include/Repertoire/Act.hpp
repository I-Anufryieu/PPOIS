#pragma once

#include "Scene.hpp"

#include <string>
#include <vector>

class Act {
public:
    Act(int number, std::string title);
    ~Act() = default;

    void add_scene(Scene scene);
    int total_duration() const;
    Scene& find_scene(int number);

    int get_number() const;
    const std::string& get_title() const;
    const std::vector<Scene>& get_scenes() const;

private:
    int number_;
    std::string title_;
    std::vector<Scene> scenes_;
};
