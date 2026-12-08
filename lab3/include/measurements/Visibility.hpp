#pragma once

#include <string>

class Visibility {
public:
    explicit Visibility(double meters);

    double kilometres() const;
    std::string classify() const;
    bool is_poor() const;
    bool can_see(double distance_m) const;

    double meters() const;

private:
    double meters_;
};
