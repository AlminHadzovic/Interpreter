#pragma once
#include <iostream>
#include <fstream>
#include <string>

class Redirect {
private:
    ostream& os;
    streambuf* oldBuffer;
    ofstream file;
public:
    Redirect(ostream& os, const string& filename, bool isRedirectedTrunc, bool isRedirectedApp) : os(os) {
        if (isRedirectedTrunc) {
            file.open(filename);
            oldBuffer = os.rdbuf();
            os.rdbuf(file.rdbuf());
        }
        else if (isRedirectedApp) {
        file.open(filename, ios::app);
            oldBuffer = os.rdbuf();
            os.rdbuf(file.rdbuf());
        }
    }
    ~Redirect() {
        os.rdbuf(oldBuffer);
    }
};