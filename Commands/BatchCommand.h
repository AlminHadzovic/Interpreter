#pragma once
#include "../Commands.h"
#include "../Parser.h"

class Parser;
class BatchCommand : public UnaryCommands {
    public:
    BatchCommand(vector<string> line, Parser * pars, Program * program, Reader * reader);
    virtual void execute() override;
    private:
    vector<string> line;
    Parser* parser;
    Program * program;
};
