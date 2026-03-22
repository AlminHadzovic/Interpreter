#include "TimeCommand.h"

void TimeCommand::execute() {
    time_t now = time(nullptr);
    tm* local = localtime(&now);
    cout << local->tm_hour << ':' << local->tm_min << ':' << local->tm_sec;
}
