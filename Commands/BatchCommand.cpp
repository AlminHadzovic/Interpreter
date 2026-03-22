#include "BatchCommand.h"
#include <string>

#include "../Exceptions.h"

BatchCommand::BatchCommand(vector<string> line, Parser*pars, Program * program, Reader * reader) : parser(pars) , program(program), line(line) {
    this->reader = reader;
}

void BatchCommand::execute() {
    line.erase(line.begin());
    ifstream file(line[0]);
    if (!file.is_open()) {
        throw  FileNotFoundException(line[0]);
    }
    for (string line; getline(file, line); ) {
        try {
            CommandStruct* cmd = parser->parseCommand(line, program, reader, parser);
            if (cmd) {
                if (cmd->isRedirectedTrunc || cmd->isRedirectedApp) {
                    Redirect r(cout,cmd->filename,cmd->isRedirectedTrunc,cmd->isRedirectedApp);
                    cmd->cmd->execute();
                }
                else {
                    cmd->cmd->execute();
                    cout << endl;
                }

            }
        } catch ( OSException&e) {
            cout <<e.getMessage();
        }
        catch (SyntaxException&e) {
            cout << e.getMessage();
        }
        catch (LexicalException&e) {
            cout << e.getMessage();
        }
        catch (SemanticException&e) {
            cout <<e.getMessage();
        }
        catch (MemoryException&e) {
            cout <<e.getMessage();
        }
    }
    file.close();
}
