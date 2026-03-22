#include "TouchCommand.h"
#include <filesystem>

TouchCommand::TouchCommand(vector<string> line) : line(line){}

void TouchCommand::execute() {
    string filename = line[1];
    if (filesystem::exists(filename)) {
        throw FileAlreadyExistsException(filename);
    }
    fstream file(filename, ios::app); // ovde pravim fajl bro!
    // file << "nesto nesto pisem ja" << endl; - OVAKO DODAJEM STA PISE U NOVI FAJL.
    file.close();
}
