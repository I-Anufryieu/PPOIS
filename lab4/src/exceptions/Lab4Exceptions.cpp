#include "Lab4Exceptions.hpp"

Lab4Exception::Lab4Exception(const std::string& message)
    : std::runtime_error(message) {}

InvalidBookException::InvalidBookException(const std::string& message)
    : Lab4Exception(message) {}
