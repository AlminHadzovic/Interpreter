#pragma once
#include "../Commands.h"
#include "../Exceptions.h"

class WcCommand : public BinaryCommand {
public:
    WcCommand(vector<string> tokens, Reader*reader, string line); //dodao sam string line u constr komande zbog wc -c
    virtual void execute() override;
private:
    string line;
    vector<string> tokens;
};