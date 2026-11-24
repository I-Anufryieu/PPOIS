#pragma once

enum class Clothing_type{
    Coat,
    Jacket,  
    Umbrella,   
    Hat,        
    Bag,       
    Other
};

class ClothingItem{
private:
    Clothing_type clothing_type_;

public:
    Clothing_type get_clothing_type(){ return clothing_type_;}

};