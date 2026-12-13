// Проверки должны работать и при сборке Release.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>

#include "libraries.hpp"

#include <sstream>

using namespace std;

void testFlags() {
    istringstream input(
        "LDLIBS+=-lm -lpthread\n"
        "\t$(CXX) main.o -lstdc++ -lm\n");
    const auto libraries = readLibraries(input);

    assert(libraries.size() == 4u);
    assert(libraries[0].name == "m");
    assert(libraries[1].name == "pthread");
    assert(libraries[2].name == "stdc++");
    assert(libraries[2].line == 2u);
    assert(libraries[3].name == "m");
}

void testJoinedFlags() {
    istringstream input(
        "LDLIBS = -l z -l:libsample.a\r\n"
        "LDLIBS += -lz\r\n");
    const auto libraries = readLibraries(input);

    assert(libraries.size() == 1u);
    assert(libraries[0].name == "z");
    assert(libraries[0].line == 2u);
}

void testAllowedNames() {
    istringstream input(" m \r\n\n\tpthread  m\n");
    const set<string> expected{"m", "pthread"};
    assert(readAllowedNames(input) == expected);
}

void testForbiddenNames() {
    const vector<Library> libraries{{"m", 1}, {"z", 1}, {"z", 3}};
    const auto forbidden = findForbidden(libraries, {"m"});

    assert(forbidden.size() == 2u);
    assert(forbidden[0].name == "z");
    assert(forbidden[0].line == 1u);
    assert(forbidden[1].line == 3u);
    assert(findForbidden(libraries, {"m", "z"}).empty());
}

int main() {
    testFlags();
    testJoinedFlags();
    testAllowedNames();
    testForbiddenNames();
}
