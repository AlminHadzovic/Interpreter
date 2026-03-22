#include "Parser.h"
#include "Exceptions.h"

CommandStruct* Parser::parseCommand(string line, Program* program, Reader* reader, Parser* parser) {
    // DEO U KOM PROVERAVAM PIPE!
    bool lastIsRedirectTrunc = false;
    bool lastIsRedirectedApp = false;
    string gfilename;
    vector<string> segments;
    string current = "";
    bool inQuotes = false;
    for (char c : line) {
        if (c == '"') inQuotes = !inQuotes;
        if (c == '|' && !inQuotes) {
            segments.push_back(current);
            current = "";
        } else {
            current += c;
        }
    }
    if (!current.empty()) segments.push_back(current);

    vector<CommandStruct*> commands;


    //ZA SVAKU KOMANDU POSEBNO CEPAM
    for (auto seg : segments) {
        vector<string> tokens = tokenize(seg);
        checkArgs(line);
        checkLexical(line);
        if (tokens.empty()) continue;
        bool redirectTrunc = false;
        bool redirectApp = false;
        bool inputRedirected = false;
        string ofilename = "";
        string ifilename = "";
        bool inQuotes = false;
        for (size_t i = 0; i < seg.size(); i++) {
            char c = seg[i];
            if (c == '"') inQuotes = !inQuotes;
            if (!inQuotes) {
                if (c == '>') {
                    if (i + 1 < seg.size() && seg[i+1] == '>') {
                        redirectApp = true;
                        size_t start = i + 2;
                        while (start < seg.size() && seg[start] == ' ') start++;

                        size_t end = start;
                        while (end < seg.size() && seg[end] != ' ' && seg[end] != '<' && seg[end] != '>') end++;

                        ofilename = seg.substr(start, end - start);
                        i++; //
                    } else {
                        redirectTrunc = true;
                        size_t start = i + 1;
                        while (start < seg.size() && seg[start] == ' ') start++;

                        size_t end = start;
                        while (end < seg.size() && seg[end] != ' ' && seg[end] != '<' && seg[end] != '>') end++;

                        ofilename = seg.substr(start, end - start);
                    }
                }
                else if (c == '<') {
                    inputRedirected = true;

                    size_t start = i + 1;
                    while (start < seg.size() && seg[start] == ' ') start++;

                    size_t end = start;
                    while (end < seg.size() && seg[end] != ' ' && seg[end] != '<' && seg[end] != '>') end++;

                    ifilename = seg.substr(start, end - start);
                }
            }
        }
        // BRISEM IZ LINIJE ONE ZA REDIREKCIJU BLUD
        bool InQuotes2 = false;
        for (size_t index= 0; index< seg.size(); index++) {
            char c = seg[index];
            if (c == '"') InQuotes2 = !InQuotes2;
            if (!InQuotes2 && (seg[index] == '>' || seg[index] == '<')) {
                seg = seg.substr(0, index);
            }
        }
        tokens.clear();
        tokens = tokenize(seg);
       Reader *cmdReader = reader;
        if (inputRedirected) {
            cmdReader = new FileReader(ifilename);
        }

        Commands* command = nullptr;
        string cmd = tokens[0];
        if (cmd == "echo" || cmd == "touch" || cmd == "prompt" || cmd == "truncate" || cmd == "rm" || cmd == "batch") {
            command = parseUnary(tokens, cmdReader, seg, program, parser);
        } else if (cmd == "time" || cmd == "date") {
            command = parseZero(cmd, tokens, line);
        } else if (cmd == "wc" || cmd == "head") {
            command = parseBinary(tokens, cmdReader, seg);
        } else if (cmd == "tr") {
            command = parseTernary(tokens, cmdReader, seg);
        } else {
            throw UnknownCommandException(cmd);
        }
        CommandStruct* result = new CommandStruct();
        result->cmd = command;
        result->isRedirectedTrunc = redirectTrunc;
        result->isRedirectedApp = redirectApp;
        result->filename = ofilename; // OUTPUTFILE
        result->inputfilename =ifilename; // INPUTFILE
        result->isInputRedirect= inputRedirected;
        lastIsRedirectedApp = redirectApp;
        lastIsRedirectTrunc = redirectTrunc;
        gfilename = ofilename;

        commands.push_back(result);
    }
    if (commands.size() > 1) {
        return new CommandStruct{ new PipeCommand(commands, lastIsRedirectTrunc,lastIsRedirectedApp, gfilename), false, false, false, ""};
    } else if (commands.size() == 1) {
        return commands[0];
    }
    return nullptr;
}
vector<string> Parser::tokenize(string line) {
    vector<string> tokens;
    stringstream ss(line); // ovo mi sve podeli na tokene lagano :>)
    string token;
    while (ss>>token) {
        tokens.push_back(token);
    }
    return tokens;
}

Commands * Parser::parseTernary(vector<string> tokens, Reader *reader, string line) {
    if (tokens[0] == "tr") {
        return new TrCommand(tokens, reader,line);
    }
}

Commands * Parser::parseBinary(vector<string> tokens, Reader *reader, string line) {
    if (tokens[0] == "wc") {
        if (tokens.size() > 3) {
            if (tokens[2].front() != '"' || tokens.back().back() != '"') {
                throw ArgumentException(tokens[0] ,2);
            }
        }
        if (tokens[1].back() != 'w' && tokens[1].back() != 'c' ) {
            throw  OptionException();
        }
        return new WcCommand(tokens,reader,line);
    } // nalazi se u velikom ifu radi lakse nadogradnje, ako za neku funkciju budem morao da dodam opt ili vise njih
    if (tokens[0] == "head") {
        if (tokens.size()<2) throw OptionException();
        if (!isdigit(tokens[1].back()) || tokens[1].front() != '-') {
            throw  OptionException();
        }
        return new HeadCommand(tokens, reader);
    }
}

Commands *Parser::parseUnary(vector<string> tokens, Reader * reader, string line, Program* program, Parser * pars) {
    if (tokens[0] == "echo") {
        return new EchoCommand(tokens,reader, line);
    }
    if (tokens[0] == "touch") {
        if (tokens.size() > 2) {
            throw  ArgumentException(tokens[0] ,1);
        }
        return new TouchCommand(tokens);
    }
    if (tokens[0] == "prompt") {
        return new PromptCommand(tokens, program,line);
    }
    if (tokens[0] == "truncate") {
        if (tokens.size() > 2) {
            throw  ArgumentException(tokens[0] ,1);
        }
        return new TruncateCommand(tokens);
    }
    if (tokens[0] == "rm") {
        if (tokens.size() > 2) {
            throw ArgumentException(tokens[0] ,1);
        }
        return new RmCommand(tokens);
    }
    if (tokens[0] == "batch") {
        if (tokens.size() != 2) {
            throw  ArgumentException(tokens[0] ,1);
        }
        return new BatchCommand(tokens,pars, program, reader);
    }
    return nullptr;
}

Commands *Parser::parseZero(string com, vector<string> tokens, string line) {

    if (com == "time") {
        if (tokens.size() > 1) throw  ArgumentException(com,0);
        return new TimeCommand();
    }
    else if (com == "date") {
        if (tokens.size() > 1) throw  ArgumentException(com,0);
        return new DateCommand();
    }
}

