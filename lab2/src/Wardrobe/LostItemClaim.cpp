#include "LostItemClaim.hpp"

#include "TheatreException.hpp"

#include <utility>

LostItemClaim::LostItemClaim(int claim_id, std::string item_description,
                             std::string claimant_name)
    : claim_id_(claim_id),
      item_description_(std::move(item_description)),
      claimant_name_(std::move(claimant_name)) {
    if (claim_id_ <= 0) {
        throw TheatreException("Идентификатор заявки должен быть положительным");
    }
    if (item_description_.empty()) {
        throw TheatreException("Описание потерянной вещи не может быть пустым");
    }
    if (claimant_name_.empty()) {
        throw TheatreException("Имя заявителя не может быть пустым");
    }
}

void LostItemClaim::resolve() {
    if (is_resolved_) {
        throw TheatreException("Заявка уже решена");
    }
    is_resolved_ = true;
}

void LostItemClaim::reject() {
    if (is_resolved_) {
        throw TheatreException("Заявка уже решена");
    }
    is_resolved_ = true;
}

bool LostItemClaim::matches_item(const std::string& description) const {
    return item_description_ == description;
}

int LostItemClaim::get_claim_id() const {
    return claim_id_;
}

const std::string& LostItemClaim::get_item_description() const {
    return item_description_;
}

const std::string& LostItemClaim::get_claimant_name() const {
    return claimant_name_;
}

bool LostItemClaim::is_resolved() const {
    return is_resolved_;
}
