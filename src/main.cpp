#include "libraries.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace std;

ifstream openInput(string path) {
    ifstream input(path);
    if (!input) {
        throw runtime_error("не получилось открыть файл по пути " + path);
    }

    return input;
}

int main(int argc, char* argv[]) {
    const bool listMode = argc == 3 && string(argv[1]) == "list";
    const bool checkMode = argc == 4 && string(argv[1]) == "check";

    if (!listMode && !checkMode) {
        cerr << "Используйте так:\n"
             << "sec2 list <Makefile>\n"
             << "sec2 check <Makefile> <allowed.txt>\n";
        return 2;
    }

    try {
        ifstream makefile = openInput(argv[2]);
        const vector<Library> libraries = readLibraries(makefile);
        if (listMode) {
            set<string> printed;
            for (const Library& library : libraries) {
                bool added = printed.insert(library.name).second;
                if (added) {
                    cout << library.name << '\n';
                }
            }

            return 0;
        }

        ifstream allowedFile = openInput(argv[3]);
        
        const set<string> allowed = readAllowedNames(allowedFile);
        const vector<Library> forbidden = findForbidden(libraries, allowed);

        for (const Library& library : forbidden) {
            cout << argv[2] << ':' << library.line << ": библиотека не разрешена: " << library.name << '\n';
        }

        if (forbidden.empty()) {
            return 0;
        } else {
            return 1;
        }

    } catch (const exception& e) {
        cerr << e.what() << '\n';
        return 2;
    }
}


