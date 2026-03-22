#pragma once
#include "../Commands.h"
#include "../Exceptions.h"

class EchoCommand : public UnaryCommands {
public:
    EchoCommand(vector<string> line, Reader*reader, string l);
    virtual void execute() override;
private:
    string l;
    vector<string> line;
};