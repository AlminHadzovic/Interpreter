#include "EchoCommand.h"

#include <algorithm>

EchoCommand::EchoCommand(vector<string> line, Reader*reader, string l) : line(line) , l(l) {
    this->reader = reader;
}

void EchoCommand::execute() {
    line.erase(line.begin()); // brisem echo token eto onako
    if (!line.empty()) {
        if (line[0].front() == '"' && line.back().back() != '"') {
            throw UnClosedException("Unclosed quotation!");
        }
        if (line[0].front() == '"' && line.back().back() == '"') { // proveram da li je ovo onaj prvi mod, u liniji
            bool inSentence = false;
            string final;
            for (char c: l) {
                if (c == '"') {
                    inSentence = !inSentence;
                }
                if (inSentence && c!= '"') {
                    final += c;
                }
            }
            cout << final;
        }

        else  {
            ifstream file(line[0]);
            if (file.is_open()) {
                string l;
                while (getline(file, l)) {
                    cout << l;
                    if (!file.eof()) {
                        cout << endl;
                    }
                }
            }
            else {
               throw  FileNotFoundException(line[0]); // baca exception da ne postoji fajl!
            }
        }
        return;
    }
    vector<string> buffer;
    string l;

    while (true) {
        l = reader->getLine();
        if (reader->isEof() && l.empty()) {
            break;
        }
        buffer.push_back(l);
        if (reader->isEof()) {
            break;
        }
    }
    cin.clear();
    for (size_t i = 0; i < buffer.size(); i++) {

        cout << buffer[i];
        if (i != buffer.size() - 1) {
            cout << endl;
        }
    }
}