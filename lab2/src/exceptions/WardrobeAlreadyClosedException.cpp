#include "WardrobeAlreadyClosedException.hpp"

WardrobeAlreadyClosedException::WardrobeAlreadyClosedException(const std::string& message)
    : TheatreException(message) {}
