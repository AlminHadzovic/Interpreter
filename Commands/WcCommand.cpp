#include "WcCommand.h"


WcCommand::WcCommand(vector<string> tokens, Reader *reader, string line) : tokens(tokens), line(line) {
    this->reader = reader;
}
void WcCommand::execute() {
    int cnt = 0;
    if (tokens[1] == "-w") { // delim na dva velika slucaja, ako je -w i -c, a njih na 3, da li je sve i liniji, bash mode ili cita iz fajla!
        if (tokens.size() < 3) {
            tokens.erase(tokens.begin());
            tokens.erase(tokens.begin());
            int cnt = 0;
            string token;
            while (!reader->isEof()) {
                string line = reader->getLine();
                stringstream ss(line);
                while (ss >> token) {
                    cnt++;
                }
            }
            cout << cnt;
            cin.clear(); // cistim cin da bi mi eof radio!
            return;
        }

        if (tokens[2]. front() == '"' && tokens.back().back() != '"') throw UnClosedException("Unclosed quotation");
        if (tokens[2].front() == '"' && tokens.back().back() == '"') {
            tokens[2].erase(begin(tokens[2]));
            tokens.back().pop_back();
            tokens.erase(tokens.begin());
            tokens.erase(tokens.begin());
            for (auto l : tokens) {
                if (l != "") {
                    cnt++;
                }
            }
        }
        else if (tokens[2].front() == '<') {
            string filename = tokens[2].substr(1);
            ifstream file(filename);
            cout << filename << endl;
            if (!file) {throw FileNotFoundException(filename);}
            vector<string> buffer;
            string token;
            string l;
            while (getline(file, l)) {
                stringstream ss(l);
                while (ss >> token) {
                    buffer.push_back(token);
                }
                cnt+= buffer.size();
                buffer.clear();
            }
        }
        else {
            ifstream file(tokens[2]);
            vector<string> buffer;
            string l;
            string token;
            if (file) {
                while (getline(file, l)) {
                    stringstream ss(l);
                    while (ss >> token) {
                        buffer.push_back(token);
                    }
                    cnt+= buffer.size();
                    buffer.clear();
                }
            }
            else {
                throw  FileNotFoundException(tokens[2]);
            }
        }
        cout << cnt;
        return;
    }


    if (tokens[1] == "-c") {
        if (tokens.size() < 3) { // prvo ulazim u bash mode!
            tokens.erase(tokens.begin()); // brisem wc i -c
            tokens.erase(tokens.begin());
            char c;
            while (reader->getInput()->get(c)) {
                if (reader->isEof()) {break;}
                cnt++;
            }
            cin.clear();
            cout << cnt;
            return;
        }

        if (tokens[2]. front() == '"' && tokens.back().back() != '"') throw UnClosedException("Unclosed quotation");
        if (tokens[2].front() == '"' && tokens.back().back() == '"') {
        bool inSentence = false;
            for (char c : line) {
                if ( c == '"') {
                    inSentence = !inSentence;
                }
                if (inSentence && c != '"') {
                    cnt++;
                }
            }
            cout <<cnt;
            return;
        }
        else if (tokens[2].front() == '<') {
            string filename = tokens[2].substr(1);
            ifstream file(filename);
            if (!file) {throw  FileNotFoundException(filename);}
            char c;
            while (file.get(c)) {
                cnt++;
            }
        }
        else {
            ifstream file(tokens[2]);
            if (!file) {
                throw FileNotFoundException(tokens[2]);
            }
            char c;
            while (file.get(c)) {
                cnt++;
            }
        }
        cout << cnt;
        return;
    }
}