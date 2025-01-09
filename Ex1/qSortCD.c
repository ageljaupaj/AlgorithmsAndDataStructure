#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "qSortCD.h"

// Funzione di confronto tra due righe, in base al tipo di ordinamento
int compareRows(const void *a, const void *b, enum SortType sortType) {
    const Row *rowA = *(const Row **)a;
    const Row *rowB = *(const Row **)b;

    // Confronto basato sul tipo di ordinamento
    switch (sortType) {
        case INT:
            return rowA->int2 - rowB->int2; // Confronto sui valori interi
        case FLOAT:
            if (rowA->float1 < rowB->float1) return -1; // Confronto sui valori float
            if (rowA->float1 > rowB->float1) return 1;
            return 0;
        case STRING:
            return strcmp(rowA->string, rowB->string); // Confronto sui valori stringa
        default:
            return 0; // Caso di default
    }
}

// Funzione di ordinamento quicksort
void quick_sort(void **base, size_t nitems, int (*compar)(const void *, const void*, enum SortType), enum SortType sortType) {
    // Caso base: se ci sono meno di 2 elementi, non è necessario ordinare
    if (nitems < 2) {
        return;
    }

    void *pivot = base[nitems / 2]; // Seleziona il pivot come elemento centrale
    void **left = base; // Puntatore all'inizio dell'array
    void **right = base + nitems - 1; // Puntatore alla fine dell'array

    // Partizione dell'array
    while (left <= right) {
        // Trova un elemento maggiore o uguale al pivot da sinistra
        while (compar(left, &pivot, sortType) < 0) {
            left++;
        }
        // Trova un elemento minore o uguale al pivot da destra
        while (compar(right, &pivot, sortType) > 0) {
            right--;
        }
        // Se i puntatori sono validi, scambia gli elementi
        if (left <= right) {
            void *temp = *left;
            *left = *right;
            *right = temp;
            left++; // Avanza il puntatore sinistro
            right--; // Rallenta il puntatore destro
        }
    }

    // Chiamata ricorsiva sui due sotto-array
    quick_sort(base, right - base + 1, compar, sortType); // Ordina la parte sinistra
    quick_sort(left, base + nitems - left, compar, sortType); // Ordina la parte destra
}