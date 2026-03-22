#pragma once
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

class Reader {
protected:
    istream* input;
    public:
    virtual string getLine() = 0;
    virtual ~Reader() {};
    virtual bool isEof() = 0;
    istream* getInput() {
        return input;
    }
};

class ConsoleReader :public Reader {
    public:
    ConsoleReader();
    virtual string getLine() override;
    virtual bool isEof() override;
};

class FileReader : public Reader {
    public:
    FileReader(const string& path);
    virtual string getLine() override;
    virtual bool isEof() override;
    private:
    ifstream file;
};

class StreamReader : public Reader {
    istringstream streaminput;
public:
    StreamReader(string&stream);
    virtual string getLine() override;
    virtual bool isEof() override;
};