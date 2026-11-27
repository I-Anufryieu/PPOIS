#pragma once

#include <string>

class LostItemClaim {
public:
    LostItemClaim(int claim_id, std::string item_description, std::string claimant_name);
    ~LostItemClaim() = default;

    void resolve();
    void reject();
    bool matches_item(const std::string& description) const;

    int get_claim_id() const;
    const std::string& get_item_description() const;
    const std::string& get_claimant_name() const;
    bool is_resolved() const;

private:
    int claim_id_;
    std::string item_description_;
    std::string claimant_name_;
    bool is_resolved_ = false;
};
