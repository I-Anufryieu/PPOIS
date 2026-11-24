#include <WardrobeAttendant.hpp>
#include <WardrobeExceptions.hpp>

Hanger& get_hanger(){}

int WardrobeAttendant::accept_items(std::vector<std::unique_ptr<ClothingItem>> items){
    if(!wardrobe_.is_open()) throw WardrobeAlreadyClosedException("Гардероб закрыт");
    Token& token = wardrobe_.find_free_token();
    token.issue_token();
    int id = token.get_id();
    Hanger& hanger = wardrobe_.get_hanger_by_id(id);
    for(auto& item : items){
        hanger.add_item(std::move(item));
    }
    return id;
}