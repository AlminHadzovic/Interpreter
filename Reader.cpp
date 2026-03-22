#include "Reader.h"
#include <iostream>
#include <fstream>
#include <sstream>

#include "Exceptions.h"


ConsoleReader::ConsoleReader() {
    input = &cin;
}

string ConsoleReader::getLine() {
    string line;
    getline(cin,line);
    return line;
}

bool ConsoleReader::isEof() {
    return cin.eof(); // ovo mi vraca bool
}

FileReader::FileReader(const string &path) : file(path) {
    input = &file;
    if (!file.is_open()) throw FileNotFoundException(path);
}

string FileReader::getLine() {
    string line;
    getline(file, line);
    return line;
}

bool FileReader::isEof() {
    return file.eof();
}

StreamReader::StreamReader(string &stream)  : streaminput(stream) {
    input = &streaminput;
}

string StreamReader::getLine() {
    string line;
    getline(streaminput, line);
    return line;
}
bool StreamReader::isEof() {
    return streaminput.eof();
}