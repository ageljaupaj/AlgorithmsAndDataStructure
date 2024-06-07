#ifndef YOUR_SORTING_CODE_H
#define YOUR_SORTING_CODE_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

typedef struct {
    int int1;
    char string[100]; 
    int int2;
    float float1;
} Row;

enum SortType { INT, FLOAT, STRING };
int compareRows(const void *a, const void *b, enum SortType sortType);

void quick_sort(void **base, size_t nitems, int (*compar)(const void *, const void*, enum SortType), enum SortType sortType);

#endif /* YOUR_SORTING_CODE_H */