#include "libraries.hpp"

#include <sstream>

using namespace std;

vector<Library> readLibraries(istream& input) {
    vector<Library> libraries;
    string line;
    size_t lineNumber = 0;
    const char* nameCharacters =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_.+-";

    while (getline(input, line)) {
        ++lineNumber;
        const size_t comment = line.find('#');
        if (comment != string::npos) {
            line.erase(comment);
        }

        istringstream words(line);
        string word;
        while (words >> word) {
            // Для записи LDLIBS=-lm берём часть после знака =.
            const size_t equals = word.find('=');
            if (word.front() != '-' && equals != string::npos) {
                word.erase(0, equals + 1);
            }
            if (word.size() < 3 || word.compare(0, 2, "-l") != 0) {
                continue;
            }

            const string name = word.substr(2);
            if (name.front() != '-' && name.find_first_not_of(nameCharacters) == string::npos) {
                libraries.push_back({name, lineNumber});
            }
        }
    }

    return libraries;
}

set<string> readAllowedNames(istream& input) {
    set<string> allowed;
    string name;
    while (input >> name) {
        allowed.insert(name);
    }
    return allowed;
}

vector<Library> findForbidden(const vector<Library>& libraries, const set<string>& allowed) {
    vector<Library> forbidden;
    for (const Library& library : libraries) {
        if (allowed.count(library.name) == 0) {
            forbidden.push_back(library);
        }
    }
    return forbidden;
}
