#pragma once
#include "../Commands.h"
#include "../Exceptions.h"

class TruncateCommand : public UnaryCommands {
    public:
    TruncateCommand(vector<string> line);
    virtual void execute() override;
    private:
    vector<string> line;
};