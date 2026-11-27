#pragma once

#include "Hanger.hpp"
#include "LostItemClaim.hpp"
#include "Token.hpp"
#include "WardrobeRecord.hpp"

#include <string>
#include <vector>

class Wardrobe {
public:
    Wardrobe(std::string name, int hanger_count, int token_count);
    ~Wardrobe() = default;

    void open();
    void close();
    WardrobeRecord accept_item(int item_id, std::string description);
    int return_item(int token_number);
    Hanger& find_free_hanger();
    Token& issue_token();
    LostItemClaim register_claim(const std::string& description, const std::string& claimant_name);
    void resolve_claim(int claim_id);
    int count_stored() const;

    const std::string& get_name() const;
    const std::vector<Hanger>& get_hangers() const;
    const std::vector<Token>& get_tokens() const;
    const std::vector<WardrobeRecord>& get_records() const;
    const std::vector<LostItemClaim>& get_claims() const;
    bool is_open() const;

private:
    std::string name_;
    std::vector<Hanger> hangers_;
    std::vector<Token> tokens_;
    std::vector<WardrobeRecord> records_;
    std::vector<LostItemClaim> claims_;
    bool is_open_ = false;
    int next_record_id_ = 1;
};
