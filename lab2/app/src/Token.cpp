#include "Token.hpp"
#include "WardrobeExceptions.hpp"

void Token::issue_token(){
    if(status_==Token_status::Issued) throw TokenAlreadyIssuedException("Жетон уже выдан");
    status_ = Token_status::Issued;
}