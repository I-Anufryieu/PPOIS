#include "Wardrobe.hpp"
#include "WardrobeExceptions.hpp"

Wardrobe::Wardrobe(int capacity){
    hangers_.reserve(capacity);
    tokens_.reserve(capacity);
    for (int i = 1; i <= capacity; ++i) {
        hangers_.emplace_back(i);
        tokens_.emplace_back(i); 
    }
}

void Wardrobe::open(){
    if(!is_open_) set_state(true);
    else throw WardrobeAlreadyOpenException("Гардероб уже открыт");
}

void Wardrobe::close() {
    if (is_open_) set_state(false);
    else throw WardrobeAlreadyClosedException("Гардероб уже закрыт");   
}

Token& Wardrobe::find_free_token(){
    for(auto& token : tokens_){
        if(token.get_status() == Token_status::Available) return token;
        throw NoAvailableTokensException("Нет свободных номерков");
    }
}

Hanger& Wardrobe::get_hanger_by_id(int id){
    for(auto& hanger : hangers_){
        if(hanger.get_id() == id) return hanger;
    }
}