#include "TheatreExceptions.hpp"

class TokenAlreadyIssuedException : public TheatreException  {
public:
    explicit TokenAlreadyIssuedException(const std::string& message) 
        : TheatreException(message) {}
};