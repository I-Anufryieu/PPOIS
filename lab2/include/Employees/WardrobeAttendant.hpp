#pragma once
#include "Wardrobe.hpp"

class Wardrobe;

class WardrobeAttendant{
private:
    Wardrobe& wardrobe_;
public:
    explicit WardrobeAttendant(Wardrobe& wardrobe) : wardrobe_(wardrobe) {}
    void start_shift(){ wardrobe_.open(); }    
    void end_shift(){ wardrobe_.close(); }
    int accept_items(std::vector<std::unique_ptr<ClothingItem>> items);
};


