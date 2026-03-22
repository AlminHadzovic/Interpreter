#include "PromptCommand.h"
#include "../Program.h"

PromptCommand::PromptCommand(vector<string> line, Program *program,string linija)  : program(program), line(line) , linija(linija){};

void PromptCommand::execute() {
        string symbol;
        size_t first = linija.find('"');
        if (first == string::npos) return;
        size_t second = linija.find('"', first + 1);
        if (second == string::npos) return;
        symbol = linija.substr(first + 1, second - first - 1);
        program->setSymbol(symbol);
    }