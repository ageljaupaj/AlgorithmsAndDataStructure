#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../mergeSortTest.h"

int main() {
    char inputFileName[100];
    printf("Enter input file name: ");
    scanf("%s", inputFileName);

    FILE *inputFile = fopen(inputFileName, "r");
    if (inputFile == NULL) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    int numOutputFiles;
    printf("How many CSV files do you want to create for this file: ");
    scanf("%d", &numOutputFiles);

    char outputFileName[100];
    enum SortType sortTypes[numOutputFiles];

    for (int i = 0; i < numOutputFiles; i++) {
        printf("Enter sort type (0 for INT, 1 for FLOAT, 2 for STRING) for sort %d: ", i + 1);
        scanf("%d", &sortTypes[i]);
    }

    size_t maxRows = 20000000;
    Row **rows = malloc(maxRows * sizeof(Row *));
    if (rows == NULL) {
        perror("Memory allocation error");
        fclose(inputFile);
        exit(EXIT_FAILURE);
    }

    size_t numRows = 0;
    while (numRows < maxRows) {
        rows[numRows] = malloc(sizeof(Row));
        if (rows[numRows] == NULL) {
            perror("Memory allocation error");
            fclose(inputFile);
            exit(EXIT_FAILURE);
        }
        int result = fscanf(inputFile, "%d,%99[^,],%d,%f\n", &rows[numRows]->int1, rows[numRows]->string, &rows[numRows]->int2, &rows[numRows]->float1);
        if (result == EOF) {
            break;
        } else if (result != 4) {
            printf("Incomplete or incorrectly formatted row at line %zu\n", numRows + 1);
            perror("Memory allocation error");
            fclose(inputFile);
            exit(EXIT_FAILURE);
        }
        numRows++;
    }

    fclose(inputFile);

    for (int i = 0; i < numOutputFiles; i++) {
        clock_t start = clock();

        merge_sort((void **)rows, numRows, compareRows, sortTypes[i]);

        clock_t end = clock();
        double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

        const char* sortTypeName;
        switch (sortTypes[i]) {
            case INT:
                sortTypeName = "INT";
                break;
            case FLOAT:
                sortTypeName = "FLOAT";
                break;
            case STRING:
                sortTypeName = "STRING";
                break;
            default:
                sortTypeName = "UNKNOWN";
        }

        printf("Time taken for sort %d (%s): %.2f seconds\n", i + 1, sortTypeName, time_spent);

        snprintf(outputFileName, sizeof(outputFileName), "%s_sorted_%d.csv", inputFileName, i + 1);
        FILE *outputFile = fopen(outputFileName, "w");
        if (outputFile == NULL) {
            perror("Error creating output file");
            exit(EXIT_FAILURE);
        }

        for (size_t j = 0; j < numRows; j++) {
            fprintf(outputFile, "%d,%s,%d,%f\n", rows[j]->int1, rows[j]->string, rows[j]->int2, rows[j]->float1);
        }

        fclose(outputFile);
    }

    for (size_t i = 0; i < numRows; i++) {
        free(rows[i]);
    }
    free(rows);

    return 0;
}