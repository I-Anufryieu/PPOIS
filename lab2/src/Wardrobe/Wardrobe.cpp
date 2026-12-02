#include "Wardrobe.hpp"

#include "NoAvailableTokensException.hpp"
#include "TheatreException.hpp"
#include "WardrobeAlreadyClosedException.hpp"

#include <utility>

Wardrobe::Wardrobe(std::string name, int hanger_count, int token_count)
    : name_(std::move(name)) {
    if (name_.empty()) {
        throw TheatreException("Название гардероба не может быть пустым");
    }
    if (hanger_count <= 0) {
        throw TheatreException("Количество вешалок должно быть положительным");
    }
    if (token_count <= 0) {
        throw TheatreException("Количество номерков должно быть положительным");
    }
    for (int number = 1; number <= hanger_count; ++number) {
        hangers_.emplace_back(number);
    }
    for (int number = 1; number <= token_count; ++number) {
        tokens_.emplace_back(number, number);
    }
}

void Wardrobe::open() {
    if (is_open_) {
        throw TheatreException("Гардероб уже открыт");
    }
    is_open_ = true;
}

void Wardrobe::close() {
    if (!is_open_) {
        throw TheatreException("Гардероб уже закрыт");
    }
    is_open_ = false;
}

WardrobeRecord Wardrobe::accept_item(int item_id, std::string description) {
    if (!is_open_) {
        throw WardrobeAlreadyClosedException("Гардероб закрыт, приём вещей невозможен");
    }
    if (item_id <= 0) {
        throw TheatreException("Идентификатор вещи должен быть положительным");
    }
    if (description.empty()) {
        throw TheatreException("Описание вещи не может быть пустым");
    }
    Hanger& hanger = find_free_hanger();
    Token& token = issue_token();
    hanger.hang(item_id);
    WardrobeRecord record(next_record_id_, item_id, hanger.get_number(), token.get_number());
    ++next_record_id_;
    records_.push_back(record);
    return record;
}

int Wardrobe::return_item(int token_number) {
    if (!is_open_) {
        throw WardrobeAlreadyClosedException("Гардероб закрыт, выдача вещей невозможна");
    }
    for (auto& record : records_) {
        if (record.is_open() && record.matches_token(token_number)) {
            std::size_t index = static_cast<std::size_t>(record.get_hanger_number() - 1);
            Hanger& hanger = hangers_[index];
            hanger.free();
            tokens_[static_cast<std::size_t>(record.get_token_number() - 1)].return_token();
            record.close_record();
            return record.get_item_id();
        }
    }
    throw TheatreException("Запись по номерку не найдена");
}

Hanger& Wardrobe::find_free_hanger() {
    for (auto& hanger : hangers_) {
        if (hanger.is_free()) {
            return hanger;
        }
    }
    throw TheatreException("Нет свободных вешалок");
}

Token& Wardrobe::issue_token() {
    for (auto& token : tokens_) {
        if (!token.is_issued() && !token.is_lost()) {
            token.issue();
            return token;
        }
    }
    throw NoAvailableTokensException("Нет свободных номерков");
}

LostItemClaim Wardrobe::register_claim(const std::string& description,
                                       const std::string& claimant_name) {
    if (!is_open_) {
        throw WardrobeAlreadyClosedException("Гардероб закрыт, заявка невозможна");
    }
    int claim_id = static_cast<int>(claims_.size()) + 1;
    claims_.emplace_back(claim_id, description, claimant_name);
    return claims_.back();
}

void Wardrobe::resolve_claim(int claim_id) {
    for (auto& claim : claims_) {
        if (claim.get_claim_id() == claim_id) {
            claim.resolve();
            return;
        }
    }
    throw TheatreException("Заявка о потере не найдена");
}

int Wardrobe::count_stored() const {
    int total = 0;
    for (const auto& hanger : hangers_) {
        if (!hanger.is_free()) {
            ++total;
        }
    }
    return total;
}

const std::string& Wardrobe::get_name() const {
    return name_;
}

const std::vector<Hanger>& Wardrobe::get_hangers() const {
    return hangers_;
}

const std::vector<Token>& Wardrobe::get_tokens() const {
    return tokens_;
}

const std::vector<WardrobeRecord>& Wardrobe::get_records() const {
    return records_;
}

const std::vector<LostItemClaim>& Wardrobe::get_claims() const {
    return claims_;
}

bool Wardrobe::is_open() const {
    return is_open_;
}
