#pragma once
#include "../Commands.h"
#include "../Exceptions.h"

class Program;

class PromptCommand : public UnaryCommands {
    public:
    PromptCommand(vector<string> line, Program* program, string linija);
    virtual void execute() override;
    private:
    vector<string> line;
    string linija;
    Program* program;
};

