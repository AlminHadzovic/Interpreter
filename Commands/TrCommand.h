#pragma once
#include "../Commands.h"

class TrCommand : public TernaryCommand{
public:
    TrCommand(vector<string> line, Reader*reader, string l);
    virtual void execute() override;
private:
    string l;
    vector<string> line;
};