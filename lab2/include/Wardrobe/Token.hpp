#pragma once

enum class Token_status{
    Available,
    Issued,
    Lost
};


class Token{
private:
    int token_id_;    
    Token_status status_ = Token_status::Available;
public:
    const int get_id() const { return token_id_; }
    const Token_status get_status() const { return status_; }
    void return_token(){ status_ = Token_status::Available; }
    void issue_token();
    void mark_lost();
};

