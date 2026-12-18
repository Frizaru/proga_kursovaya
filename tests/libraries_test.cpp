#include <cassert>

#include "libraries.hpp"

#include <sstream>

using namespace std;

void testFlags() {
    istringstream input(
        "LDLIBS += -lm -lpthread\n"
        "\t$(CXX) main.o -lstdc++ -lm\n");
    const vector<Library> libraries = readLibraries(input);

    assert(libraries.size() == 4);
    assert(libraries[0].name == "m");
    assert(libraries[1].name == "pthread");
    assert(libraries[2].name == "stdc++");
    assert(libraries[2].line == 2u);
    assert(libraries[3].name == "m");
}

void testJoinedFlags() {
    istringstream input(
        "LDLIBS = -l:libsample.a\n"
        "LDLIBS += -lz\n");
    const vector<Library> libraries = readLibraries(input);

    assert(libraries.size() == 1);
    assert(libraries[0].name == "z");
    assert(libraries[0].line == 2);
}

void testAllowedNames() {
    istringstream input(" m \n\n\tpthread  m\n");
    const set<string> expected{"m", "pthread"};
    assert(readAllowedNames(input) == expected);
}

void testForbiddenNames() {
    const vector<Library> libraries{{"m", 1}, {"z", 1}, {"z", 3}};
    const vector<Library> forbidden = findForbidden(libraries, {"m"});

    assert(forbidden.size() == 2);
    assert(forbidden[0].name == "z");
    assert(forbidden[0].line == 1);
    assert(forbidden[1].line == 3);
    assert(findForbidden(libraries, {"m", "z"}).empty());
}

int main() {
    testFlags();
    testJoinedFlags();
    testAllowedNames();
    testForbiddenNames();
}
