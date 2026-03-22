#include "DateCommand.h"

void DateCommand::execute() {
    time_t now = time(nullptr);
    tm* local = localtime(&now);
    int day = local->tm_mday;
    int month = local->tm_mon + 1; // meseci od 0-11, zato dodajemo 1
    int year = local->tm_year + 1900; // godine se mere od 1900
    cout << day << "." << month << "." << year;
}