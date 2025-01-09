#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "mergeSort.h"

int main() {
    char inputFileName[100];
    printf("Enter input file name: ");
    scanf("%s", inputFileName); // Richiede il nome del file di input

    // Apre il file di input in modalità lettura
    FILE *inputFile = fopen(inputFileName, "r");
    if (inputFile == NULL) {
        perror("Error opening input file"); // Se il file non può essere aperto, stampa un errore
        exit(EXIT_FAILURE);
    }

    int numOutputFiles;
    printf("How many CSV files do you want to create for this file: ");
    scanf("%d", &numOutputFiles); // Chiede il numero di file CSV di output da creare

    char outputFileName[100];
    enum SortType sortTypes[numOutputFiles];

    // Richiede all'utente di selezionare il tipo di ordinamento per ciascun file di output
    for (int i = 0; i < numOutputFiles; i++) {
        printf("Enter sort type (0 for INT, 1 for FLOAT, 2 for STRING) for sort %d: ", i + 1);
        scanf("%d", &sortTypes[i]); // Legge il tipo di ordinamento scelto
    }

    // Alloca memoria per l'array di righe, con un massimo di 20 milioni di righe
    size_t maxRows = 20000000;
    Row **rows = malloc(maxRows * sizeof(Row *));
    if (rows == NULL) {
        perror("Memory allocation error"); // Se l'allocazione di memoria fallisce, stampa un errore
        fclose(inputFile);
        exit(EXIT_FAILURE);
    }

    size_t numRows = 0;
    // Legge i dati dal file di input fino a raggiungere il massimo di righe o la fine del file
    while (numRows < maxRows) {
        rows[numRows] = malloc(sizeof(Row)); // Alloca memoria per ogni riga
        if (rows[numRows] == NULL) {
            perror("Memory allocation error"); // Se l'allocazione fallisce, stampa un errore
            fclose(inputFile);
            exit(EXIT_FAILURE);
        }
        // Legge i dati dalla riga del file
        int result = fscanf(inputFile, "%d,%99[^,],%d,%f\n", &rows[numRows]->int1, rows[numRows]->string, &rows[numRows]->int2, &rows[numRows]->float1);
        if (result == EOF) {
            break; // Se la fine del file è raggiunta, esce dal ciclo
        } else if (result != 4) {
            printf("Incomplete or incorrectly formatted row at line %zu\n", numRows + 1); // Se i dati non sono completi o formattati correttamente
            perror("Memory allocation error");
            fclose(inputFile);
            exit(EXIT_FAILURE);
        }
        numRows++; // Incrementa il numero di righe lette
    }

    fclose(inputFile); // Chiude il file di input

    // Per ogni tipo di ordinamento richiesto, esegue il sort e salva i risultati in un nuovo file CSV
    for (int i = 0; i < numOutputFiles; i++) {
        clock_t start = clock(); // Inizia il timer per misurare il tempo di ordinamento

        // Esegui l'ordinamento delle righe
        merge_sort((void **)rows, numRows, compareRows, sortTypes[i]);

        clock_t end = clock(); // Termina il timer
        double time_spent = (double)(end - start) / CLOCKS_PER_SEC; // Calcola il tempo impiegato

        // Determina il nome del tipo di ordinamento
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

        // Crea il nome del file di output
        snprintf(outputFileName, sizeof(outputFileName), "%s_sorted_%d.csv", inputFileName, i + 1);
        FILE *outputFile = fopen(outputFileName, "w"); // Apre il file di output in modalità scrittura
        if (outputFile == NULL) {
            perror("Error creating output file"); // Se non riesce a creare il file, stampa un errore
            exit(EXIT_FAILURE);
        }

        // Scrive i dati ordinati nel file di output
        for (size_t j = 0; j < numRows; j++) {
            fprintf(outputFile, "%d,%s,%d,%f\n", rows[j]->int1, rows[j]->string, rows[j]->int2, rows[j]->float1);
        }

        fclose(outputFile); // Chiude il file di output
    }

    // Libera la memoria allocata per le righe
    for (size_t i = 0; i < numRows; i++) {
        free(rows[i]);
    }
    free(rows); // Libera la memoria per l'array di righe

    return 0; // Fine del programma
}