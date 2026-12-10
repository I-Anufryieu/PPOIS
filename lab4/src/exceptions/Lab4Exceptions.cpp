#include "Lab4Exceptions.hpp"

Lab4Exception::Lab4Exception(const std::string& message)
    : std::runtime_error(message) {}

InvalidBookException::InvalidBookException(const std::string& message)
    : Lab4Exception(message) {}

GraphException::GraphException(const std::string& message)
    : Lab4Exception(message) {}

VertexNotFoundException::VertexNotFoundException(const std::string& message)
    : GraphException(message) {}

EdgeNotFoundException::EdgeNotFoundException(const std::string& message)
    : GraphException(message) {}

DuplicateVertexException::DuplicateVertexException(const std::string& message)
    : GraphException(message) {}

DuplicateEdgeException::DuplicateEdgeException(const std::string& message)
    : GraphException(message) {}

LoopEdgeException::LoopEdgeException(const std::string& message)
    : GraphException(message) {}

InvalidIteratorException::InvalidIteratorException(const std::string& message)
    : GraphException(message) {}
