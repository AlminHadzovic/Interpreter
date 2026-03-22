#include "HeadCommand.h"
#include "../Exceptions.h"

HeadCommand::HeadCommand(vector<string> tokens, Reader *reader) : tokens(tokens) {
    this->reader = reader;
}

void HeadCommand::execute() {
    int n = stoi(tokens[1].substr(2));
    if (tokens.size() == 2) {
        vector<string> buffer;
        string l;
        while (true) {
            l = reader->getLine();
            if (reader -> isEof()) {
                break;
            }
            buffer.push_back(l);
        }
        cin.clear();
        if (n > buffer.size()) {
            throw  UnInitializedException();
        }
        for (int i = 0; i < n; i++) {
            cout << buffer[i];
            if (i != n - 1) {
                cout << endl;
            }
        }
    }
    else {
        ifstream file(tokens[2]);
        if (!file) {throw  FileNotFoundException(tokens[2]);}
        string provera;
        string line;
        int i = 0;
        int counter = 0;
        while (getline(file, provera)) {
            counter++;
        }
        if (n > counter) {
            throw UnInitializedException();
        }
        file.close();
        file.open(tokens[2]);
        while (getline(file, line) && i < n ) {
            cout << line;
            if (i != n-1) cout << endl;
            i++;
        }
    }
}