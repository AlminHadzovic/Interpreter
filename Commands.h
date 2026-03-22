#pragma once
#include <string>
#include <ctime>
#include <iostream>
#include <vector>
#include "Reader.h"
using namespace std;

class Commands {
    public:
    virtual void execute() = 0;
    void setReader(Reader* reader) {this->reader = reader; };
protected:
    Reader* reader;
};


class UnaryCommands : public Commands {
    public:
    virtual void execute() = 0;
};

class ZeroCommands : public Commands {
    public:
    virtual void execute() = 0;
};

class BinaryCommand : public Commands {
    public:
    virtual void execute() = 0;
};

class TernaryCommand : public Commands {
    public:
    virtual void execute() = 0;
};