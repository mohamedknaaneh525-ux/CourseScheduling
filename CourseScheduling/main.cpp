#include "Algorithms.h"
#include <iostream>
using namespace std;
static void printCourse(const Course& c) {
    cout << c.id << ' ' << c.start << ' ' << c.finish << ' ' << c.enrollments << '\n';
}
static void printSelection(const vector<Course>& courses) {
    long long sum = 0;
    for (const Course& c : courses) sum += c.enrollments;
    cout << courses.size() << ' ' << sum << '\n';
    for (const Course& c : courses) printCourse(c);
}
int main() {
    size_t n;
    if (!(cin >> n)) return 0;
    vector<Course> courses(n);
    for (Course& c : courses) cin >> c.id >> c.start >> c.finish >> c.enrollments;
    vector<Course> sorted = courses;
    mergeSort(sorted);
    vector<Course> count = selectCourses(sorted);
    vector<vector<Course>> rooms = allocateClassrooms(courses);
    vector<Course> enrollments = selectCoursesDP(sorted);
    cout << "COUNT\n";
    printSelection(count);
    cout << "ROOMS\n" << rooms.size() << '\n';
    for (size_t i = 0; i < rooms.size(); ++i)
        for (const Course& c : rooms[i]) { cout << i+1 << ' '; printCourse(c); }
    cout << "ENROLLMENTS\n";
    printSelection(enrollments);
}
