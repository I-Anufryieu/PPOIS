#include "ActorUnavailableException.hpp"

ActorUnavailableException::ActorUnavailableException(const std::string& message)
    : TheatreException(message) {}
