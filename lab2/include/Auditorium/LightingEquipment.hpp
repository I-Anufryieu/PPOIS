#pragma once

#include <string>

class LightingEquipment {
public:
    LightingEquipment(std::string name, std::string color);
    ~LightingEquipment() = default;

    void turn_on();
    void turn_off();
    void set_intensity(int percent);
    void change_color(const std::string& color);

    const std::string& get_name() const;
    const std::string& get_color() const;
    int get_intensity_percent() const;
    bool is_on() const;

private:
    std::string name_;
    std::string color_;
    int intensity_percent_ = 0;
    bool is_on_ = false;
};
