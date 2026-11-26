#pragma once

#include <string>

class SoundEquipment {
public:
    SoundEquipment(std::string name, int max_volume_db);
    ~SoundEquipment() = default;

    void turn_on();
    void turn_off();
    void set_volume(int volume_db);
    bool is_working() const;

    const std::string& get_name() const;
    int get_max_volume_db() const;
    int get_current_volume_db() const;
    bool is_on() const;

private:
    std::string name_;
    int max_volume_db_;
    int current_volume_db_ = 0;
    bool is_on_ = false;
};
