#pragma once
#include "../Commands.h"
#include "../Exceptions.h"

class TimeCommand : public ZeroCommands {
public:
    virtual void execute() override;
};
