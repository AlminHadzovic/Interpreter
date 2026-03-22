#include "Program.h"
int main() {
    ConsoleReader reader;
    Parser parser;
    Program program;
    program.run(&reader,&parser);
    return 0; // uredno napisam main cpp
}