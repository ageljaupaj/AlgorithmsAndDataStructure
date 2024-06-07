// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include "quickSort.h"

// static int compareRows(const void *a, const void *b, enum SortType sortType) {
//     const Row *rowA = *(const Row **)a;
//     const Row *rowB = *(const Row **)b;

//     switch (sortType) {
//         case INT:
//             return rowA->int2 - rowB->int2;
//         case FLOAT:
//             return (int)(rowA->float1 - rowB->float1);
//         case STRING:
//             return strcmp(rowA->string, rowB->string);
//         default:
//             return 0;
//     }
// }


// int main() {
//     //starting time dhe ne fund kur mbaron ending time. he ne fund ending time - starting time dhe bj stamp(ne sekonda)
//     FILE *file = fopen("test.csv", "r+");
//     if (file == NULL) {
//         perror("Error opening file");
//         exit(EXIT_FAILURE);
//     }
 
//     size_t maxRows = 11;
//     Row **rows = malloc(maxRows * sizeof(Row *));
//     if (rows == NULL) {
//         perror("Memory allocation error");
//         fclose(file);
//         exit(EXIT_FAILURE);
//     }

//     size_t numRows = 0;
//     while (numRows < maxRows) {
//         rows[numRows] = malloc(sizeof(Row));
//         if (rows[numRows] == NULL) {
//             perror("Memory allocation error");
//             fclose(file);
//             exit(EXIT_FAILURE);
//         }
//         int result = fscanf(file, "%d,%99[^,],%d,%f\n", &rows[numRows]->int1, rows[numRows]->string, &rows[numRows]->int2, &rows[numRows]->float1);
//         if (result == EOF) {
//             break;
//         } else if (result != 4) {
//             printf("Incomplete or incorrectly formatted row at line %zu\n", numRows + 1);
//             perror("Memory allocation error");
//             fclose(file);
//             exit(EXIT_FAILURE);
//         }
//         numRows++;
//     }

    
//     Row **intRows = malloc(numRows * sizeof(Row *));
//     Row **floatRows = malloc(numRows * sizeof(Row *));
//     Row **stringRows = malloc(numRows * sizeof(Row *));
//     if (intRows == NULL || floatRows == NULL || stringRows == NULL) {
//         perror("Memory allocation error");
//         fclose(file);
//         exit(EXIT_FAILURE);
//     }

//     enum SortType sortType;
//     for (sortType = INT; sortType <= STRING; sortType++) {
//         if (sortType == INT) {
//             memcpy(intRows, rows, numRows * sizeof(Row *));
//         } else if (sortType == FLOAT) {
//             memcpy(floatRows, rows, numRows * sizeof(Row *));
//         } else if (sortType == STRING) {
//             memcpy(stringRows, rows, numRows * sizeof(Row *));
//         }
//        if (sortType == INT) {
//             quick_sort((void **)intRows, numRows, compareRows, sortType);
//         } else if (sortType == FLOAT) {
//             quick_sort((void **)floatRows, numRows, compareRows, sortType);
//         } else if (sortType == STRING) {
//             quick_sort((void **)stringRows, numRows, compareRows, sortType);
//         }
//         char filename[20];
//         if (sortType == INT) {
//             sprintf(filename, "sorted_int.csv");
//         } else if (sortType == FLOAT) {
//             sprintf(filename, "sorted_float.csv");
//         } else if (sortType == STRING) {
//             sprintf(filename, "sorted_string.csv");
//         }

//         FILE *sortedFile = fopen(filename, "w");
//         if (sortedFile == NULL) {
//             perror("Error opening file");
//             exit(EXIT_FAILURE);
//         }

//         for (size_t i = 0; i < numRows; i++) {
//             if (sortType == INT) {
//                 fprintf(sortedFile, "%d,%s,%d,%f\n", intRows[i]->int1, intRows[i]->string, intRows[i]->int2, intRows[i]->float1);
//             } else if (sortType == FLOAT) {
//                 fprintf(sortedFile, "%d,%s,%d,%f\n", floatRows[i]->int1, floatRows[i]->string, floatRows[i]->int2, floatRows[i]->float1);
//             } else if (sortType == STRING) {
//                 fprintf(sortedFile, "%d,%s,%d,%f\n", stringRows[i]->int1, stringRows[i]->string, stringRows[i]->int2, stringRows[i]->float1);
//             }
//         }

//         fclose(sortedFile);
//     }

//     fclose(file);

//     for (size_t i = 0; i < numRows; i++) {
//         free(rows[i]);
//     }
//     free(rows);
//     free(intRows);
//     free(floatRows);
//     free(stringRows);

//     return 0;
// }

// void quick_sort(void **base, size_t nitems, int (*compar)(const void *, const void*, enum SortType), enum SortType sortType) {
//     if (nitems < 2) {
//         return;
//     }

//     void *pivot = base[nitems / 2];
//     void **left = base;
//     void **right = base + nitems - 1;

//     while (left <= right) {
//         while (compar(left, &pivot, sortType) < 0) {
//             left++;
//         }
//         while (compar(right, &pivot, sortType) > 0) {
//             right--;
//         }
//         if (left <= right) {
//             void *temp = *left;
//             *left = *right;
//             *right = temp;
//             left++;
//             right--;
//         }
//     }

//     quick_sort(base, right - base + 1, compar, sortType);
//     quick_sort(left, base + nitems - left, compar, sortType);
// }