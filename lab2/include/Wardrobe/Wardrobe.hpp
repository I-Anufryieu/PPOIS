#pragma once
#include "Hanger.hpp"
#include "Token.hpp"
#include "ClothingItem.hpp"
#include <map>
#include <vector>


class Wardrobe{
private:
    std::vector<Hanger> hangers_;
    std::vector<Token> tokens_;
    bool is_open_ = false;
    
public:
    Wardrobe(int);
    bool set_state(bool state){ is_open_ = state; }
    bool is_open(){ return is_open_; }
    void open();
    void close();
    Token& find_free_token();
    Hanger& get_hanger_by_id(int id);
};