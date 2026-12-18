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
            if (word.size() < 3) {
                continue;
            }

            if (word[0] != '-' || word[1] != 'l') {
                continue;
            }           

            const string name = word.substr(2);
            if (name[0] == '-') {
                continue;
            }
            
            if (name.find_first_not_of(nameCharacters) != string::npos) {
                continue;
            }

            libraries.push_back({name, lineNumber});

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
