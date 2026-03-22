#pragma once
#include "../Commands.h"
#include "../Exceptions.h"

class RmCommand : public UnaryCommands {
public:
    RmCommand(vector<string> line);
    virtual void execute() override;
    private:
    vector<string>line;
};