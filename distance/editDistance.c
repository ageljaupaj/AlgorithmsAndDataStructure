#include <stdio.h>
#include <string.h>

#define MAX_LEN 100

int min(int a, int b, int c) {
    int min = a;
    if (b < min) {
        min = b;
    }
    if (c < min) {
        min = c;
    }
    return min;
}

int edit_distance_recursive(const char *s1, const char *s2, int m, int n) {
    if (m == 0) {
        return n;
    }
    if (n == 0) {
        return m;
    }
    if (s1[m - 1] == s2[n - 1]) {
        return edit_distance_recursive(s1, s2, m - 1, n - 1);
    }
    return 1 + min(edit_distance_recursive(s1, s2, m, n - 1),
                   edit_distance_recursive(s1, s2, m - 1, n),
                   edit_distance_recursive(s1, s2, m - 1, n - 1));
}

int edit_distance(const char *s1, const char* s2) {
    return edit_distance_recursive(s1, s2, strlen(s1), strlen(s2));
}

int main() {
    char s1[MAX_LEN], s2[MAX_LEN];
    printf("Enter first string: ");
    scanf("%s", s1);
    printf("Enter second string: ");
    scanf("%s", s2);

    int distance = edit_distance(s1, s2);
    printf("Edit distance between \"%s\" and \"%s\" is %d\n", s1, s2, distance);

    return 0;
}