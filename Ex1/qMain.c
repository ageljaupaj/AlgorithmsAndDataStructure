#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "qSortCD.h"

int main() {
    char inputFileName[100]; // Nome del file di input
    printf("Enter input file name: ");
    scanf("%s", inputFileName);

    // Apertura del file di input in modalità lettura
    FILE *inputFile = fopen(inputFileName, "r");
    if (inputFile == NULL) {
        perror("Errore apertura file input");
        exit(EXIT_FAILURE);
    }

    int numOutputFiles; // Numero di file di output da generare
    printf("Quanti file CSV vuoi creare per questo file: ");
    scanf("%d", &numOutputFiles);

    char outputFileName[100]; // Nome del file di output
    enum SortType sortTypes[numOutputFiles]; // Array per memorizzare i tipi di ordinamento

    // Richiesta all'utente del tipo di ordinamento per ogni file di output
    for (int i = 0; i < numOutputFiles; i++) {
        printf("Tipo di ordinamento (0 per INT, 1 per FLOAT, 2 per STRING) per sort %d: ", i + 1);
        scanf("%d", &sortTypes[i]);
    }

    // Allocazione della memoria per le righe del file
    size_t maxRows = 20000000; // Numero massimo di righe
    Row **rows = malloc(maxRows * sizeof(Row *));
    if (rows == NULL) {
        perror("Errore allocazione memoria");
        fclose(inputFile);
        exit(EXIT_FAILURE);
    }

    size_t numRows = 0; // Contatore per il numero di righe lette
    // Lettura delle righe dal file di input
    while (numRows < maxRows) {
        rows[numRows] = malloc(sizeof(Row)); // Allocazione memoria per una riga
        if (rows[numRows] == NULL) {
            perror("Errore allocazione memoria");
            fclose(inputFile);
            exit(EXIT_FAILURE);
        }
        // Lettura di una riga e parsing dei valori
        int result = fscanf(inputFile, "%d,%99[^,],%d,%f\n", &rows[numRows]->int1, rows[numRows]->string, &rows[numRows]->int2, &rows[numRows]->float1);
        if (result == EOF) {
            break; // Fine del file
        } else if (result != 4) {
            printf("Riga non valida o incompleta alla linea %zu\n", numRows + 1);
            fclose(inputFile);
            exit(EXIT_FAILURE);
        }
        numRows++; // Incremento del numero di righe
    }

    fclose(inputFile); // Chiusura del file di input

    // Ordinamento e scrittura nei file di output
    for (int i = 0; i < numOutputFiles; i++) {
        clock_t start = clock(); // Tempo di inizio dell'ordinamento

        // Ordinamento delle righe usando quick sort
        quick_sort((void **)rows, numRows, compareRows, sortTypes[i]);

        clock_t end = clock(); // Tempo di fine dell'ordinamento
        double time_spent = (double)(end - start) / CLOCKS_PER_SEC; // Calcolo del tempo impiegato

        // Determinazione del nome del tipo di ordinamento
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

        // Output del tempo impiegato per l'ordinamento
        printf("Tempo impiegato per sort %d (%s): %.2f secondi\n", i + 1, sortTypeName, time_spent);

        // Creazione del file di output
        snprintf(outputFileName, sizeof(outputFileName), "%s_sorted_%d.csv", inputFileName, i + 1);
        FILE *outputFile = fopen(outputFileName, "w");
        if (outputFile == NULL) {
            perror("Errore creazione file output");
            exit(EXIT_FAILURE);
        }

        // Scrittura delle righe ordinate nel file di output
        for (size_t j = 0; j < numRows; j++) {
            fprintf(outputFile, "%d,%s,%d,%f\n", rows[j]->int1, rows[j]->string, rows[j]->int2, rows[j]->float1);
        }

        fclose(outputFile); // Chiusura del file di output
    }

    // Liberazione della memoria allocata
    for (size_t i = 0; i < numRows; i++) {
        free(rows[i]);
    }
    free(rows);

    return 0; // Fine del programma
}