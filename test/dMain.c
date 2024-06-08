#include <stdio.h>
#include <string.h>
#include "../editDistance.h"
#define MAX_LEN 100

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