#pragma once

#include <string>

enum class ClothingType {
    Coat,
    Jacket,
    Umbrella,
    Hat,
    Bag,
    Other
};

class ClothingItem {
public:
    ClothingItem(int item_id, ClothingType type, std::string description);
    ~ClothingItem() = default;

    void store();
    void return_to_owner();
    std::string describe() const;
    bool matches_type(ClothingType type) const;

    int get_item_id() const;
    ClothingType get_type() const;
    const std::string& get_description() const;
    bool is_stored() const;

private:
    int item_id_;
    ClothingType type_;
    std::string description_;
    bool is_stored_ = false;
};
