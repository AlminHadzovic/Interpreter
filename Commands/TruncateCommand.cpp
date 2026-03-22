#include "TruncateCommand.h"
#include <filesystem>

TruncateCommand::TruncateCommand(vector<string> line) : line(line) {}
void TruncateCommand::execute() {
    if (!filesystem::exists(line[1])) {
        throw FileNotFoundException(line[1]);
    }
    ofstream file(line[1], ios::trunc);
    file.close();
}