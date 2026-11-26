#pragma once

#include <string>

class Curtain {
public:
    Curtain(std::string color, int opening_seconds);
    ~Curtain() = default;

    void open();
    void close();
    void toggle();
    void change_color(const std::string& color);

    const std::string& get_color() const;
    bool is_open() const;
    int get_opening_seconds() const;

private:
    std::string color_;
    bool is_open_ = false;
    int opening_seconds_;
};
