#include <stdexcept>
#include <string>

class TheatreException : public std::runtime_error{
public:
    explicit TheatreException(const std::string& message) 
        : std::runtime_error(message) {}    
};