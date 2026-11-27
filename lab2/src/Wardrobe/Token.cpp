#include "Token.hpp"

#include "InvalidTokenStateException.hpp"
#include "TheatreException.hpp"
#include "TokenAlreadyIssuedException.hpp"
#include "TokenAlreadyLostException.hpp"

Token::Token(int token_id, int number) : token_id_(token_id), number_(number) {
    if (token_id_ <= 0) {
        throw TheatreException("Идентификатор номерка должен быть положительным");
    }
    if (number_ <= 0) {
        throw TheatreException("Номер номерка должен быть положительным");
    }
}

void Token::issue() {
    if (is_lost_) {
        throw InvalidTokenStateException("Потерянный номерок нельзя выдать");
    }
    if (is_issued_) {
        throw TokenAlreadyIssuedException("Номерок уже выдан");
    }
    is_issued_ = true;
}

void Token::return_token() {
    if (is_lost_) {
        throw InvalidTokenStateException("Потерянный номерок нельзя вернуть");
    }
    if (!is_issued_) {
        throw InvalidTokenStateException("Нельзя вернуть невыданный номерок");
    }
    is_issued_ = false;
}

void Token::mark_lost() {
    if (is_lost_) {
        throw TokenAlreadyLostException("Номерок уже отмечен как потерянный");
    }
    if (!is_issued_) {
        throw InvalidTokenStateException("Нельзя потерять невыданный номерок");
    }
    is_lost_ = true;
}

int Token::get_token_id() const {
    return token_id_;
}

int Token::get_number() const {
    return number_;
}

bool Token::is_issued() const {
    return is_issued_;
}

bool Token::is_lost() const {
    return is_lost_;
}
