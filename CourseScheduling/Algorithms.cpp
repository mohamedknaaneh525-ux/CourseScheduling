#include "Algorithms.h"
#include <algorithm>
using namespace std;

static bool before(const Course& a, const Course& b, bool byStart) {
    if (byStart) {
        if (a.start != b.start) return a.start < b.start;
        if (a.finish != b.finish) return a.finish < b.finish;
    } else {
        if (a.finish != b.finish) return a.finish < b.finish;
        if (a.start != b.start) return a.start < b.start;
    }
    return a.id < b.id;
}

static void sortRange(vector<Course>& a, vector<Course>& temp,
                      size_t left, size_t right, bool byStart) {
    if (right - left <= 1) return;
    size_t mid = left + (right - left) / 2;
    sortRange(a, temp, left, mid, byStart);
    sortRange(a, temp, mid, right, byStart);
    size_t i = left, j = mid, k = left;
    while (i < mid && j < right) {
        if (before(a[j], a[i], byStart)) temp[k++] = a[j++];
        else temp[k++] = a[i++];
    }
    while (i < mid) temp[k++] = a[i++];
    while (j < right) temp[k++] = a[j++];
    for (k = left; k < right; ++k) a[k] = temp[k];
}
static void sortCourses(vector<Course>& a, bool byStart) {
    vector<Course> temp(a.size());
    sortRange(a, temp, 0, a.size(), byStart);
}
void mergeSort(vector<Course>& courses) { sortCourses(courses, false); }

vector<Course> selectCourses(const vector<Course>& sortedCourses) {
    vector<Course> result;
    for (const Course& c : sortedCourses)
        if (result.empty() || result.back().finish <= c.start)
            result.push_back(c);
    return result;
}

vector<vector<Course>> allocateClassrooms(const vector<Course>& courses) {
    vector<Course> sorted = courses;
    sortCourses(sorted, true);
    vector<vector<Course>> rooms;
    for (const Course& c : sorted) {
        size_t best = rooms.size();
        for (size_t i = 0; i < rooms.size(); ++i) {
            int finish = rooms[i].back().finish;
            if (finish <= c.start &&
                (best == rooms.size() || finish < rooms[best].back().finish))
                best = i;
        }
        if (best == rooms.size()) rooms.push_back(vector<Course>());
        rooms[best].push_back(c);
    }
    return rooms;
}

vector<Course> selectCoursesDP(const vector<Course>& sortedCourses) {
    size_t n = sortedCourses.size();
    // p[j] is the number of courses in the compatible prefix.
    vector<size_t> p(n, 0);
    vector<long long> dp(n + 1, 0);
    for (size_t j = 0; j < n; ++j) {
        for (size_t i = j; i > 0; --i) {
            if (sortedCourses[i-1].finish <= sortedCourses[j].start) {
                p[j] = i;
                break;
            }
        }
        long long take = sortedCourses[j].enrollments + dp[p[j]];
        dp[j+1] = max(take, dp[j]);
    }
    vector<Course> result;
    size_t j = n;
    while (j > 0) {
        if (dp[j] > dp[j-1]) {
            result.push_back(sortedCourses[j-1]);
            j = p[j-1];
        } else --j;
    }
    reverse(result.begin(), result.end());
    return result;
}

static bool overlap(const Course& a, const Course& b) {
    return a.start < b.finish && b.start < a.finish;
}
static bool validSubset(const vector<Course>& a, size_t mask) {
    for (size_t i = 0; i < a.size(); ++i)
        if (mask & (size_t(1) << i))
            for (size_t j = i+1; j < a.size(); ++j)
                if ((mask & (size_t(1) << j)) && overlap(a[i], a[j])) return false;
    return true;
}
size_t optimalCountExhaustive(const vector<Course>& courses) {
    size_t best = 0;
    for (size_t mask = 0; mask < (size_t(1) << courses.size()); ++mask) {
        if (!validSubset(courses, mask)) continue;
        size_t count = 0;
        for (size_t i = 0; i < courses.size(); ++i)
            if (mask & (size_t(1) << i)) ++count;
        best = max(best, count);
    }
    return best;
}
long long optimalEnrollmentsExhaustive(const vector<Course>& courses) {
    long long best = 0;
    for (size_t mask = 0; mask < (size_t(1) << courses.size()); ++mask) {
        if (!validSubset(courses, mask)) continue;
        long long sum = 0;
        for (size_t i = 0; i < courses.size(); ++i)
            if (mask & (size_t(1) << i)) sum += courses[i].enrollments;
        best = max(best, sum);
    }
    return best;
}
static void partitions(const vector<Course>& a, size_t pos,
                       vector<vector<Course>>& rooms, size_t& best) {
    if (pos == a.size()) { best = min(best, rooms.size()); return; }
    size_t count = rooms.size();
    for (size_t r = 0; r < count; ++r) {
        bool valid = true;
        for (const Course& c : rooms[r])
            if (overlap(c, a[pos])) { valid = false; break; }
        if (valid) {
            rooms[r].push_back(a[pos]);
            partitions(a, pos+1, rooms, best);
            rooms[r].pop_back();
        }
    }
    rooms.push_back(vector<Course>(1, a[pos]));
    partitions(a, pos+1, rooms, best);
    rooms.pop_back();
}
size_t minClassroomsExhaustive(const vector<Course>& courses) {
    vector<vector<Course>> rooms;
    size_t best = courses.size();
    partitions(courses, 0, rooms, best);
    return best;
}
