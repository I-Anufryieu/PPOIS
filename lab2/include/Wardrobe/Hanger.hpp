#pragma once
#include "ClothingItem.hpp"
#include <vector>
#include <memory>

class Hanger{
private:
    int id_;
    std::vector<std::unique_ptr<ClothingItem>> items_;
public:
    explicit Hanger(int id) : id_(id) {}
    bool is_empty() const { return items_.empty(); }
    int get_id(){ return id_; }
    void add_item(std::unique_ptr<ClothingItem> item){ items_.push_back(std::move(item)); }
    std::vector<std::unique_ptr<ClothingItem>> give_items(){ return std::move(items_); }
};