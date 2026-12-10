#include "libraries.hpp"

#include <sstream>

using namespace std;

static bool isLibraryName(const string& name) {
    const char* characters =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_.+-";
    // В форме -l:файл двоеточие входит в сохранённое имя.
    const size_t start = !name.empty() && name.front() == ':' ? 1 : 0;
    return start < name.size() && name[start] != '-' &&
           name.find_first_not_of(characters, start) == string::npos;
}

vector<Library> readLibraries(istream& input) {
    vector<Library> libraries;
    string line;
    size_t lineNumber = 0;
    size_t flagLine = 0;  // Ноль означает, что ищем новый флаг.
    bool continuedComment = false;

    while (getline(input, line)) {
        ++lineNumber;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        const bool continues = !line.empty() && line.back() == '\\';
        if (continues) {
            line.pop_back();
        }

        const size_t commentStart = continuedComment ? 0 : line.find('#');
        if (commentStart != string::npos) {
            line.erase(commentStart);
            continuedComment = continues;
        }

        istringstream words(line);
        string word;
        while (words >> word) {
            size_t flagStart = 0;
            const size_t equals = word.find('=');
            // В присваивании вроде LDLIBS=-lm флаг начинается после знака =.
            if (word.front() != '-' && equals != string::npos) {
                flagStart = equals + 1;
            }

            if (word.compare(flagStart, 2, "-l") == 0) {
                flagLine = lineNumber;
                word.erase(0, flagStart + 2);
                if (word.empty()) {
                    continue;  // Имя после отдельного -l берём из следующего слова.
                }
            }

            if (flagLine != 0 && isLibraryName(word)) {
                libraries.push_back({word, flagLine});
            }
            flagLine = 0;
        }
        if (!continues) {
            flagLine = 0;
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
