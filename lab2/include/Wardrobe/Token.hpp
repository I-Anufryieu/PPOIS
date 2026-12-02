#pragma once

class Token {
public:
    Token(int token_id, int number);
    ~Token() = default;

    void issue();
    void return_token();
    void mark_lost();

    int get_token_id() const;
    int get_number() const;
    bool is_issued() const;
    bool is_lost() const;

private:
    int token_id_;
    int number_;
    bool is_issued_ = false;
    bool is_lost_ = false;
};
