#include "TheatreExceptions.hpp"

class TokenAlreadyIssuedException : public TheatreException  {
public:
    explicit TokenAlreadyIssuedException(const std::string& message) 
        : TheatreException(message) {}
};

class TokenAlreadyLostException : public TheatreException  {
public:
    explicit TokenAlreadyLostException(const std::string& message) 
        : TheatreException(message) {}
};

class InvalidTokenStateException : public TheatreException  {
public:
    explicit InvalidTokenStateException(const std::string& message) 
        : TheatreException(message) {}
};

class WardrobeAlreadyOpenException : public TheatreException  {
public:
    explicit WardrobeAlreadyOpenException(const std::string& message) 
        : TheatreException(message) {}
};

class WardrobeAlreadyClosedException : public TheatreException  {
public:
    explicit WardrobeAlreadyClosedException(const std::string& message) 
        : TheatreException(message) {}
};

class NoAvailableTokensException : public TheatreException  {
public:
    explicit NoAvailableTokensException(const std::string& message) 
        : TheatreException(message) {}
};