#pragma once
#include "../Commands.h"
#include "../Exceptions.h"

class DateCommand : public ZeroCommands {
public:
    virtual void execute() override;
};
