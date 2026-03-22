#pragma once
#include "../Commands.h"
#include "../Exceptions.h"

class TouchCommand : public UnaryCommands {
public:
    TouchCommand(vector<string> line);
    virtual void execute() override;
    private:
    vector<string> line;
};
