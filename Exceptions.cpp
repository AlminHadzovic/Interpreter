#include "Exceptions.h"
#include <sstream>

ParserException::ParserException(string message) : message(message + "\n") {}
string ParserException::getMessage() { return message; }

LexicalException::LexicalException( string message)
    : ParserException(message) {}


SyntaxException::SyntaxException(string message)
    : ParserException("Syntax error: " + message) {}

UnClosedException::UnClosedException(string message) : SyntaxException("Unclosed quotation") {}

SemanticException::SemanticException(string message)
    : ParserException("Semantic error: " + message) {}

ArgumentException::ArgumentException(string name, int expectedNumArg)
    : SemanticException("Komanda " + name + " ocekuje " + to_string(expectedNumArg) + " argument(a)") {}


OptionException::OptionException()
    : SemanticException("Invalid option(s)") {}

UnknownCommandException::UnknownCommandException(string name)
    : SemanticException("Unknown command " + name) {}

OSException::OSException(string message) : message(message + "\n") {}
string OSException::getMessage() { return message; }

MultipleArgsException::MultipleArgsException(string message)  : OSException(message){}

FileException::FileException(string message) : OSException(message) {}
MemoryException::MemoryException(string message) : OSException(message) {}

UnInitializedException::UnInitializedException()
    : MemoryException("Pristupas neinicijalizovanom delu memorije!") {}

FileNotFoundException::FileNotFoundException(string name)
    : FileException("Fajl " + name + " ne postoji u direktorijumu") {}

FileAlreadyExistsException::FileAlreadyExistsException(string name)
    : FileException("Fajl " + name + " vec postoji") {}

InvalidFileNameException::InvalidFileNameException()
    : FileException("Ime fajla ne sme poceti navodnicima!") {}