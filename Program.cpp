#include "Program.h"
#include "Redirect.h"

void Program::setSymbol(string& newSymbol) {
    this->symbol = newSymbol;
}

void Program::run(ConsoleReader* reader, Parser* parser) {
    while (!reader->isEof()) {
        try { cout<< symbol << " ";
            string line = reader->getLine();
            CommandStruct* cmd = parser->parseCommand(line, this,reader,parser);
            string output;
            if (cmd) {
                if (cmd->isRedirectedTrunc || cmd->isRedirectedApp) {
                    Redirect r(cout,cmd->filename,cmd->isRedirectedTrunc,cmd->isRedirectedApp);
                    cmd->cmd->execute();
                    continue;
                }
                else {
                    /*stringstream buf;
                    streambuf* stream = cout.rdbuf();
                    cout.rdbuf(buf.rdbuf());
                    cmd->cmd->execute();
                    output = buf.str();
                    cout.rdbuf(stream);
                    if (!output.empty()) {
                        cout << output << endl;
                    }*/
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
} // u jednoj while petlji koja se prekida na eof vrsi se citanje linije, parsiranje,
// ako postoji komanda ona se executa, i hvatam greske, File i Semantic