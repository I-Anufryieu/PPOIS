#pragma once

#include "LightingEquipment.hpp"
#include "SoundEquipment.hpp"

#include <memory>
#include <string>

class Stage {
public:
    Stage(double width_m, double depth_m, double height_m);
    ~Stage() = default;

    bool can_host_scene(double width_m, double depth_m) const;
    void rotate();
    void set_scenery(const std::string& title);
    void clear_scenery();
    void install_sound(std::shared_ptr<SoundEquipment> equipment);
    void install_lighting(std::shared_ptr<LightingEquipment> equipment);
    double calculate_area() const;

    double get_width_m() const;
    double get_depth_m() const;
    double get_height_m() const;
    bool is_rotating() const;
    const std::string& get_current_scenery() const;
    const std::shared_ptr<SoundEquipment>& get_sound() const;
    const std::shared_ptr<LightingEquipment>& get_lighting() const;

private:
    double width_m_;
    double depth_m_;
    double height_m_;
    bool is_rotating_ = false;
    std::string current_scenery_;
    std::shared_ptr<SoundEquipment> sound_;
    std::shared_ptr<LightingEquipment> lighting_;
};
