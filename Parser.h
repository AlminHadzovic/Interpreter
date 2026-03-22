#pragma once
#include "Commands.h"
#include <string>
#include <vector>
#include "Reader.h"
#include "Redirect.h"
#include "Commands/AllCommands.h"

using namespace std;
class Program;
struct CommandStruct {
    Commands* cmd;
    bool isRedirectedTrunc;
    bool isRedirectedApp;
    bool isInputRedirect;
    string inputfilename;
    string filename;
};
class Parser {
private:
    vector<string> tokenize(string line);
    Commands* parseTernary(vector <string> tokens, Reader* reader, string line);
    Commands* parseBinary(vector <string> tokens, Reader* reader, string line);
    Commands* parseUnary(vector<string> tokens, Reader* reader, string line, Program* program, Parser* pars);
    Commands* parseZero(string com, vector<string> tokens, string line);
    public:
        CommandStruct* parseCommand(string line, Program* program,Reader* reader= nullptr, Parser* parser= nullptr);
    };

class PipeCommand : public Commands {
public:
    PipeCommand(vector <CommandStruct*> commands, bool isRedirectedTrunc, bool isRedirectedApp, string filename) : commands(commands) , isRedirectedApp(isRedirectedApp) , isRedirectedTrunc(isRedirectedTrunc), filename(filename) {};
    virtual void execute() override {
            string previousOutput = "";

        for (size_t i = 0; i < commands.size(); i++) {
            stringstream tempOutput;
            streambuf* oldCout = cout.rdbuf(tempOutput.rdbuf());

            if (i > 0) {
                istringstream* iss = new istringstream(previousOutput);
                Reader* pipeReader = new StreamReader(previousOutput);
                commands[i]->cmd->setReader(pipeReader);
            }

            if (i == commands.size() - 1 && (isRedirectedApp || isRedirectedTrunc)) {
                Redirect r(cout, filename, isRedirectedTrunc, isRedirectedApp);
                commands[i]->cmd->execute();
            } else {
                commands[i]->cmd->execute();
            }

            cout.rdbuf(oldCout);
            previousOutput = tempOutput.str();
        }
        if (!(isRedirectedApp || isRedirectedTrunc)) {
            cout << previousOutput;
            }
        }
private:
    vector<CommandStruct*> commands;
    bool isRedirectedTrunc;
    bool isRedirectedApp;
   string filename;
};

inline void checkLexical(const string& line) {
    bool inQuotes = false;
    vector<int> errorPositions;

    for (int i = 0; i < line.size(); i++) {
        char c = line[i];

        if (c == '"') {
            inQuotes = !inQuotes;
            continue;
        }

        if (inQuotes) continue;

        if (isalnum(c) || isspace(c) || c == '-' || c == '|' || c == '<' || c == '>' || c =='.') {
            continue;
        }
        errorPositions.push_back(i);
    }

    if (inQuotes) {
        throw UnClosedException("Unclosed quotes");
    }

    if (!errorPositions.empty()) {
        string marker(line.size(), ' ');

        for (int pos : errorPositions) {
            marker[pos] = '^';
        }
        string message = "Error - unexpected characters:\n";
        message += line + "\n";
        message += marker;
        throw LexicalException(message);
    }
}

inline void checkArgs(const string& line) {
    bool inQuotes = false;
    bool enough = false;
    int numofQuotes = 0;
    int numOfArgs = 0;
    for (int i = 0; i < line.size(); i++) {
        char c = line[i];
        if (c == '"') {
            inQuotes = !inQuotes;
            numofQuotes++;
            continue;
        }
        if (inQuotes) continue;
        if (numofQuotes ==2 && !enough) {numOfArgs++; enough = !enough;}
        if (c == '<') {numOfArgs++;}
        if (numOfArgs>1) {
            throw MultipleArgsException("Mulitple arguments detected!");
        }
    }
}