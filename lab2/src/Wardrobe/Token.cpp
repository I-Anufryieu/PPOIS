#include "Token.hpp"
#include "WardrobeExceptions.hpp"

void Token::issue_token(){
    if(status_== Token_status::Issued) throw TokenAlreadyIssuedException("Жетон уже выдан");
    status_ = Token_status::Issued;
}

void Token::mark_lost() {
    if (status_ == Token_status::Lost) {
        throw TokenAlreadyLostException("Номерок уже отмечен как потерянный");
    }
    if (status_ != Token_status::Issued) {
        throw InvalidTokenStateException("Нельзя потерять невыданный номерок");
    }
    status_ = Token_status::Lost;
}