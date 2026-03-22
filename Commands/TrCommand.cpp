#include "TrCommand.h"

#include "../Exceptions.h"


TrCommand::TrCommand(vector<string> line, Reader *reader, string l) : line(line), l(l) {
    this->reader = reader;
}

void TrCommand::execute() {
    //SETUP
    string what;
    string with;
    int cnt = 0;
    for (auto c : l ) if (c== '"') {
        cnt++;
    }
    if (cnt == 3 || cnt == 5 || cnt == 1) {
        throw UnClosedException("Unclosed quotation!");
    }
    line.erase(line.begin());
    if (line[0].front() == '"') {
        // INLINE
        size_t first = l.find('"');
        if (first == string::npos) return;

        size_t second = l.find('"', first + 1);
        if (second == string::npos) return;

        size_t third = l.find('"', second + 1);
        if (third == string::npos) return;

        size_t fourth = l.find('"', third + 1);
        if (fourth == string::npos) return;

        what = l.substr(third + 1, fourth - third - 1);


        size_t fifth = l.find('"', fourth + 1);
        size_t sixth = l.find('"', fifth + 1);

        if (fifth != string::npos && sixth != string::npos) {
            with = l.substr(fifth + 1, sixth - fifth - 1);
        } else {
            with = "";
        }

    }
    else {
        // BASH
        size_t first = l.find('"');
        if (first == string::npos) return;
        size_t second = l.find('"', first + 1);
        if (second == string::npos) return;

        what = l.substr(first + 1, second - first - 1);


        size_t third = l.find('"', second + 1);
        size_t fourth = l.find('"', third + 1);

        if (third != string::npos && fourth != string::npos) {
            with = l.substr(third + 1, fourth - third - 1);
        } else {
            with = "";
        }
    }

    //BASH

    if (line[0].front() == '-') {
        vector<string> buffer;
        string curr;
        char c;
        while (reader->getInput()->get(c)) {
            if (c == '\n') {
                buffer.push_back(curr);
                curr = "";
            } else {
                curr += c;
            }
        }
        if (!curr.empty()) {
            buffer.push_back(curr);
        }
        cin.clear();
        for (size_t i = 0; i < buffer.size(); i++) {
            string line = buffer[i];
            size_t pos = 0;
            while ((pos = line.find(what, pos)) != string::npos) {
                line.replace(pos, what.size(), with);
                pos += with.size();
            }
            cout << line;
            if (i != buffer.size() - 1) {
                cout << endl;
            }
        }
    }

    // INLINE


    else if (line[0].front() == '"') {
        size_t pos = l.find('"');

        size_t pos2 = l.find('"', pos+1);

        string final = l.substr(pos+1, pos2 - pos - 1);
        size_t posReplace = 0;
        while ((posReplace = final.find(what, posReplace)) != string::npos) {
            final.replace(posReplace, what.size(), with);
            posReplace += with.size();
        }
        cout << final;
    }
    // FILEREAD

    else {
        ifstream file(line[0]);
        if (file) {
            string l;
            while (getline(file, l)) {
                size_t pos = 0;
                while ((pos = l.find(what, pos)) != string::npos) {
                    l.replace(pos, what.size(), with);
                    pos += with.size();
                }
                cout << l;
                if (!file.eof()) cout << endl;

            }
        }
        else {
            throw FileNotFoundException(line[0]);
        }
    }
}