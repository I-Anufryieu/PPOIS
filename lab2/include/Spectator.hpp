#pragma once
#include <ClothingItem.hpp>
#include <memory>

class Spectator{
private:
    std::unique_ptr<ClothingItem> clothing_;
public:
    void take_clothing(std::unique_ptr<ClothingItem> clothing){ clothing_ = std::move(clothing); }
    std::unique_ptr<ClothingItem> give_clothing() { return std::move(clothing_); }
    
};