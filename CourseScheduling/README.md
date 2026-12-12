# Course Scheduling - Assignment 1

Student: מוחמד כנעאנה
Individual project, with lecturer approval.

## Files

- Course.h - Course structure.
- Algorithms.h - Function declarations.
- Algorithms.cpp - Algorithm implementations.
- main.cpp - Input and output.
- tests.cpp - Automated tests.
- doctest.h - Official doctest v2.4.12.
- testdata - Input and output examples.
- TestResults.png - Test results screenshot.

## Algorithms

- Merge Sort
- COUNT - Greedy algorithm
- ROOMS - Classroom allocation
- ENROLLMENTS - Dynamic programming
- Exhaustive Search

## Build and Run

Compiler: g++ 16.2.0
Standard: C++17

```sh
g++ -std=c++17 main.cpp Algorithms.cpp -o scheduling.exe
```

```sh
scheduling.exe
```

## Automated Tests

```sh
g++ -std=c++17 tests.cpp Algorithms.cpp -o tests.exe
```

```sh
tests.exe
```

## Test Results

- Test cases: 7 passed, 0 failed.
- Assertions: 10808 passed, 0 failed.
- Status: SUCCESS.