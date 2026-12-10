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

class GraphException : public Lab4Exception {
public:
    explicit GraphException(const std::string& message);
};

class VertexNotFoundException : public GraphException {
public:
    explicit VertexNotFoundException(const std::string& message);
};

class EdgeNotFoundException : public GraphException {
public:
    explicit EdgeNotFoundException(const std::string& message);
};

class DuplicateVertexException : public GraphException {
public:
    explicit DuplicateVertexException(const std::string& message);
};

class DuplicateEdgeException : public GraphException {
public:
    explicit DuplicateEdgeException(const std::string& message);
};

class LoopEdgeException : public GraphException {
public:
    explicit LoopEdgeException(const std::string& message);
};

class InvalidIteratorException : public GraphException {
public:
    explicit InvalidIteratorException(const std::string& message);
};
