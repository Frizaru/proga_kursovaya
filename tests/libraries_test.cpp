#include "libraries.hpp"

#include <gtest/gtest.h>
#include <sstream>

using namespace std;

TEST(ReadLibraries, FindsOptionsInAssignmentsAndCommands) {
    istringstream input(
        "LDLIBS+=-lm -lpthread\n"
        "\t$(CXX) main.o -lstdc++ -lm\n");
    const auto libraries = readLibraries(input);

    ASSERT_EQ(libraries.size(), 4u);
    EXPECT_EQ(libraries[0].name, "m");
    EXPECT_EQ(libraries[1].name, "pthread");
    EXPECT_EQ(libraries[2].name, "stdc++");
    EXPECT_EQ(libraries[2].line, 2u);
    EXPECT_EQ(libraries[3].name, "m");
}

TEST(ReadLibraries, SkipsCommentsAndOtherFlags) {
    istringstream input(
        "# -lignored\n"
        "LDLIBS = -L/opt/lib -pthread -DNAME=-lignored -l$(NAME) # -lignored\n");
    EXPECT_TRUE(readLibraries(input).empty());
}

TEST(ReadLibraries, ReadsOnlyJoinedFlagsOnEachLine) {
    istringstream input(
        "LDLIBS = -l z -l:libsample.a\r\n"
        "LDLIBS += -lz\r\n");
    const auto libraries = readLibraries(input);

    ASSERT_EQ(libraries.size(), 1u);
    EXPECT_EQ(libraries[0].name, "z");
    EXPECT_EQ(libraries[0].line, 2u);
}

TEST(ReadAllowedNames, ReadsNamesSeparatedByWhitespace) {
    istringstream input(" m \r\n\n\tpthread  m\n");
    const set<string> expected{"m", "pthread"};
    EXPECT_EQ(readAllowedNames(input), expected);
}

TEST(FindForbidden, ReturnsEveryOccurrenceOutsideAllowedList) {
    const vector<Library> libraries{{"m", 1}, {"z", 1}, {"z", 3}};
    const auto forbidden = findForbidden(libraries, {"m"});

    ASSERT_EQ(forbidden.size(), 2u);
    EXPECT_EQ(forbidden[0].name, "z");
    EXPECT_EQ(forbidden[0].line, 1u);
    EXPECT_EQ(forbidden[1].line, 3u);
    EXPECT_TRUE(findForbidden(libraries, {"m", "z"}).empty());
}
