#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include "Commands.h"
#include "Exceptions.h"
#include "Parser.h"
#include "Reader.h"

class Program {
public:
    void run(ConsoleReader* reader, Parser* parser);
    void setSymbol(string& newSymbol);
    void setCount(int n);
    private:
    string symbol = "$";
};