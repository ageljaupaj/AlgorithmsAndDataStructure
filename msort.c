#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct {
    int int1;
    char string[100];
    int int2;
    float float1;
} Row;

int compareRows(const void *a, const void *b) 
{
    const Row *rowA = (const Row *)a;
    const Row *rowB = (const Row *)b;
    return rowA->int2 - rowB->int2;
}

int main() 
{
    
    FILE *file = fopen("records.csv", "r+");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    
    size_t maxRows = 20000000; 
    Row *rows = malloc(maxRows * sizeof(Row));
    if (rows == NULL) {
        perror("Memory allocation error");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    size_t numRows = 0;
    while (fscanf(file, "%d,%99[^,],%d,%f\n", &rows[numRows].int1, rows[numRows].string, &rows[numRows].int2, &rows[numRows].float1) == 4) {
        numRows++;
        if (numRows >= maxRows) {
            
            break;
        }
    }

    qsort(rows, numRows, sizeof(Row), compareRows);

    
    rewind(file);

    for (size_t i = 0; i < numRows; i++) {
        fprintf(file, "%d,%s,%d,%f\n", rows[i].int1, rows[i].string, rows[i].int2, rows[i].float1);
    }

    fclose(file);

    file = fopen("records.csv", "a");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    fclose(file);
    free(rows);
    return 0;
}
