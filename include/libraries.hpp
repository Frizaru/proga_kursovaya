#pragma once

#include <cstddef>
#include <istream>
#include <set>
#include <string>
#include <vector>

using namespace std;

struct Library {
    string name;
    size_t line;
};

vector<Library> readLibraries(istream& input);
set<string> readAllowedNames(istream& input);
vector<Library> findForbidden(const vector<Library>& libraries,
                                   const set<string>& allowed);
