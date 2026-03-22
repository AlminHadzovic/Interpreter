#pragma once
#include <string>
#include <vector>
using namespace std;

class ParserException {
public:
    ParserException(string message);
    virtual string getMessage();
    virtual ~ParserException() = default;
protected:
    string message;
};

class LexicalException : public ParserException {
public:
    LexicalException(string message);
};

class SyntaxException : public ParserException {
public:
    SyntaxException(string message);
};

class UnClosedException : public SyntaxException {
public:
    UnClosedException(string message);
};


class SemanticException : public ParserException {
public:
    SemanticException(string message);
};

class ArgumentException : public SemanticException {
public:
    ArgumentException(string name, int expectedNumArg);
};

class OptionException : public SemanticException {
public:
    OptionException();
};

class UnknownCommandException : public SemanticException {
public:
    UnknownCommandException(string name);
};

class OSException {
public:
    OSException(string message);
    virtual string getMessage();
    virtual ~OSException() = default;
protected:
    string message;
};
class MultipleArgsException : public OSException {
public:
    MultipleArgsException(string message);
};
class FileException : public OSException {
public:
    FileException(string message);
};

class MemoryException : public OSException {
public:
    MemoryException(string message);
};

class UnInitializedException : public MemoryException {
public:
    UnInitializedException();
};

class FileNotFoundException : public FileException {
public:
    FileNotFoundException(string name);
};

class FileAlreadyExistsException : public FileException {
public:
    FileAlreadyExistsException(string name);
};

class InvalidFileNameException : public FileException {
public:
    InvalidFileNameException();
};