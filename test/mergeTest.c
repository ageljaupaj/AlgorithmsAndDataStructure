#include "unity.h"
#include <string.h>
#include <stdlib.h>
#include "../mergeSortTest.h"

unsigned int is_ordered(void **base, size_t nitems, int (*compar)(const void *, const void*, enum SortType), enum SortType sortType);

void setUp(void) {
    
}

void tearDown(void) {
    
}

void test_OrderByInteger(void) {
    Row **intRows = malloc(2 * sizeof(Row *));
    Row row1 = {1, "abc", 3, 1.5};
    Row row2 = {2, "def", 2, 2.5};
    intRows[0] = malloc(sizeof(Row));
    intRows[1] = malloc(sizeof(Row));
    memcpy(intRows[0], &row1, sizeof(Row));
    memcpy(intRows[1], &row2, sizeof(Row));
    merge_sort((void **)intRows, 2, compareRows, INT);
    TEST_ASSERT_EQUAL_INT(1, is_ordered((void **)intRows, 2, compareRows, INT));
}
void test_OrderByString(void) {
    Row **intRows = malloc(2 * sizeof(Row *));
    Row row1 = {1, "zbc", 3, 1.5};
    Row row2 = {2, "def", 2, 2.5};
    intRows[0] = malloc(sizeof(Row));
    intRows[1] = malloc(sizeof(Row));
    memcpy(intRows[0], &row1, sizeof(Row));
    memcpy(intRows[1], &row2, sizeof(Row));
    merge_sort((void **)intRows, 2, compareRows, STRING);
    TEST_ASSERT_EQUAL_INT(1, is_ordered((void **)intRows, 2, compareRows, INT));
}
void test_OrderByFloat(void) {
    Row **intRows = malloc(2 * sizeof(Row *));
    Row row1 = {1, "abc", 3, 4.5};
    Row row2 = {2, "def", 2, 2.5};
    intRows[0] = malloc(sizeof(Row));
    intRows[1] = malloc(sizeof(Row));
    memcpy(intRows[0], &row1, sizeof(Row));
    memcpy(intRows[1], &row2, sizeof(Row));
    merge_sort((void **)intRows, 2, compareRows, FLOAT);
    TEST_ASSERT_EQUAL_INT(1, is_ordered((void **)intRows, 2, compareRows, INT));
}
void test_Empty(void) {
    Row **intRows = malloc(2 * sizeof(Row *));
    Row row1 = {};
    intRows[0] = malloc(sizeof(Row));
    memcpy(intRows[0], &row1, sizeof(Row));
    merge_sort((void **)intRows, 2, compareRows, FLOAT);
    TEST_ASSERT_EQUAL_INT(1, is_ordered((void **)intRows, 0, compareRows, INT));
}
void test_OneRow(void) {
    Row **intRows = malloc(2 * sizeof(Row *));
    Row row1 = {1, "abc", 3, 4.5};
    intRows[0] = malloc(sizeof(Row));
    memcpy(intRows[0], &row1, sizeof(Row));
    merge_sort((void **)intRows, 2, compareRows, FLOAT);
    TEST_ASSERT_EQUAL_INT(1, is_ordered((void **)intRows, 1, compareRows, INT));
}
void test_MergeSort(void) {
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_OrderByInteger);
    RUN_TEST(test_OrderByString);
    RUN_TEST(test_OrderByFloat);
    RUN_TEST(test_MergeSort);
    RUN_TEST(test_Empty);
    RUN_TEST(test_OneRow);
    return UNITY_END();
}

unsigned int is_ordered(void **base, size_t nitems, int (*compar)(const void *, const void*, enum SortType), enum SortType sortType){
    unsigned int is_ordered = 1;
    size_t i = 1; 

    while (i < nitems && is_ordered == 1) {
        void *left = base[i - 1];
        void *right = base[i];
        
        if (compar(&left, &right, sortType) > 0) {
            is_ordered = 0;
        }
        i++;
    }
    return is_ordered;
}