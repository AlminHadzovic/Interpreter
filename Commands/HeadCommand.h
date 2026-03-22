#pragma once
#include "../Commands.h"

class HeadCommand : public BinaryCommand {
    public:
    HeadCommand(vector<string> tokens, Reader*reader);
    virtual void execute() override;
    private:
    vector<string> tokens;
};