#include "../test/unity.h"
#include <string.h>
#include <stdlib.h>
#include "editDistance.h"

void setUp(void) {
}

void tearDown(void) {
}

void test_Empty(void) {
    TEST_ASSERT_EQUAL_INT(0, edit_distance("", ""));
    TEST_ASSERT_EQUAL_INT(5, edit_distance("hello", ""));
    TEST_ASSERT_EQUAL_INT(5, edit_distance("", "world"));
}

void test_editDistance(void) {
    TEST_ASSERT_EQUAL_INT(3, edit_distance("kitten", "sitting"));
    TEST_ASSERT_EQUAL_INT(1, edit_distance("flaw", "flaws"));
    TEST_ASSERT_EQUAL_INT(2, edit_distance("gumbo", "gambol"));
    TEST_ASSERT_EQUAL_INT(0, edit_distance("book", "book"));
    TEST_ASSERT_EQUAL_INT(5, edit_distance("intention", "execution"));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_Empty);
    RUN_TEST(test_editDistance);
    return UNITY_END();
}