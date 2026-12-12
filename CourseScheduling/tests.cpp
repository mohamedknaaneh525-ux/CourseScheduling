#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Algorithms.h"
#include <random>
#include <set>
#include <tuple>
using namespace std;
static bool same(const Course& a, const Course& b) {
    return a.id == b.id && a.start == b.start && a.finish == b.finish && a.enrollments == b.enrollments;
}
static long long total(const vector<Course>& a) {
    long long sum = 0;
    for (const Course& c : a) sum += c.enrollments;
    return sum;
}
static void valid(const vector<Course>& a, const vector<Course>& input, set<string>& seen) {
    for (size_t i = 0; i < a.size(); ++i) {
        bool found = false;
        for (const Course& c : input) if (same(c, a[i])) found = true;
        CHECK(found);
        CHECK(seen.insert(a[i].id).second);
        if (i) CHECK(a[i-1].finish <= a[i].start);
    }
}
static void verify(const vector<Course>& input) {
    vector<Course> sorted = input;
    mergeSort(sorted);
    REQUIRE(sorted.size() == input.size());
    set<string> ids;
    for (size_t i = 0; i < sorted.size(); ++i) {
        bool found = false;
        for (const Course& c : input) if (same(c, sorted[i])) found = true;
        CHECK(found);
        CHECK(ids.insert(sorted[i].id).second);
        if (i) CHECK((tie(sorted[i-1].finish, sorted[i-1].start, sorted[i-1].id) <= tie(sorted[i].finish, sorted[i].start, sorted[i].id)));
    }
    auto count = selectCourses(sorted);
    auto dp = selectCoursesDP(sorted);
    auto rooms = allocateClassrooms(input);
    ids.clear(); valid(count, input, ids);
    ids.clear(); valid(dp, input, ids);
    ids.clear();
    for (const auto& room : rooms) { CHECK(!room.empty()); valid(room, input, ids); }
    CHECK(ids.size() == input.size());
    if (input.size() <= 5) {
        CHECK(count.size() == optimalCountExhaustive(input));
        CHECK(rooms.size() == minClassroomsExhaustive(input));
        CHECK(total(dp) == optimalEnrollmentsExhaustive(input));
    }
}
TEST_CASE("Sample and different objectives") {
    vector<Course> a = {{"Algorithms",540,600,4},{"Databases",600,660,4},{"Operating_Systems",540,660,11}};
    verify(a); mergeSort(a);
    CHECK(selectCourses(a).size() == 2);
    CHECK(total(selectCoursesDP(a)) == 11);
    CHECK(allocateClassrooms(a).size() == 2);
}
TEST_CASE("Empty and single course") {
    verify({}); verify({{"A",0,1,3000000000LL}});
}
TEST_CASE("Equal times and deterministic ties") {
    vector<Course> a = {{"Databases",540,600,5},{"Algorithms",540,600,5},{"Operating_Systems",600,660,2}};
    verify(a);
    auto rooms = allocateClassrooms(a);
    REQUIRE(rooms.size() == 2); REQUIRE(rooms[0].size() == 2);
    CHECK(rooms[0][0].id == "Algorithms"); CHECK(rooms[0][1].id == "Operating_Systems");
    mergeSort(a); auto dp = selectCoursesDP(a);
    REQUIRE(dp.size() == 2); CHECK(dp[0].id == "Algorithms");
}
TEST_CASE("All overlap and equal endpoints") {
    verify({{"C",2,8,4},{"A",0,8,2},{"B",0,5,7}});
    verify({{"C",4,6,2},{"A",0,2,3},{"B",2,4,4}});
}
TEST_CASE("Predecessor must search beyond immediate neighbor") {
    vector<Course> a = {{"C",4,7,10},{"B",1,5,1},{"A",0,3,10}};
    verify(a); mergeSort(a); auto dp = selectCoursesDP(a);
    REQUIRE(dp.size() == 2); CHECK(dp[0].id == "A"); CHECK(dp[1].id == "C"); CHECK(total(dp) == 20);
}
TEST_CASE("Reuse earliest free room") {
    vector<Course> a = {{"A",0,5,1},{"B",1,3,1},{"C",6,8,1},{"D",6,9,1}};
    verify(a); auto rooms = allocateClassrooms(a);
    REQUIRE(rooms.size() == 2); REQUIRE(rooms[1].size() == 2); CHECK(rooms[1][1].id == "C");
}
TEST_CASE("Fixed seed small and larger inputs") {
    mt19937 rng(2026);
    for (int t = 0; t < 240; ++t) {
        int n = t < 200 ? t % 6 : 6 + t % 25;
        vector<Course> a;
        for (int i = 0; i < n; ++i) {
            int start = int(rng() % 20);
            a.push_back({"C" + to_string(i), start, start + 1 + int(rng()%8), 1 + int(rng()%50)});
        }
        verify(a);
    }
}
