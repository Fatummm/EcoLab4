#ifndef FIBONACCI_TEST_H
#define FIBONACCI_TEST_H

#include "IEcoMemoryManager1.h"

enum { FIBONACCI_TEST_COUNT = 6 };

typedef struct {
    char_t* title;
    bool_t passed;
} LabTestResult;

bool_t RunFibonacciTests(IEcoMemoryManager1* mgr, IEcoMemoryAllocator1* mem, LabTestResult results[]);

#endif
