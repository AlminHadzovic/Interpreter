#include "RmCommand.h"
#include <filesystem>

RmCommand::RmCommand(vector<string> line)  : line(line){}

void RmCommand::execute() {
    string filename = line[1];
    if (!filesystem::exists(filename)) {
        throw FileNotFoundException(filename);
    }
    else {
        filesystem::remove(filename);
    }
}
