#pragma once

#include <stdexcept>
#include <string>

class Lab4Exception : public std::runtime_error {
public:
    explicit Lab4Exception(const std::string& message);
};

class InvalidBookException : public Lab4Exception {
public:
    explicit InvalidBookException(const std::string& message);
};
