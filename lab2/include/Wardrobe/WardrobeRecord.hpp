#pragma once

class WardrobeRecord {
public:
    WardrobeRecord(int record_id, int item_id, int hanger_number, int token_number);
    ~WardrobeRecord() = default;

    void close_record();
    bool matches_token(int token_number) const;

    int get_record_id() const;
    int get_item_id() const;
    int get_hanger_number() const;
    int get_token_number() const;
    bool is_open() const;

private:
    int record_id_;
    int item_id_;
    int hanger_number_;
    int token_number_;
    bool is_open_ = true;
};
