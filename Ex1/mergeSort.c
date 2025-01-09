#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "mergeSort.h"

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

// Funzione di fusione per il merge sort
void merge(void **base, size_t mid, size_t nitems, int (*compar)(const void *, const void*, enum SortType), enum SortType sortType) {
    size_t i = 0, j = mid, k = 0;
    void **tmp = malloc(nitems * sizeof(void *)); // Array temporaneo per le righe

    // Unisce i due sotto-array ordinati
    while (i < mid && j < nitems) {
        if (compar(&base[i], &base[j], sortType) <= 0) {
            tmp[k++] = base[i++]; // Aggiunge l'elemento dal primo sotto-array
        } else {
            tmp[k++] = base[j++]; // Aggiunge l'elemento dal secondo sotto-array
        }
    }

    // Copia gli elementi rimasti nel primo sotto-array
    while (i < mid) {
        tmp[k++] = base[i++];
    }

    // Copia gli elementi rimasti nel secondo sotto-array
    while (j < nitems) {
        tmp[k++] = base[j++];
    }

    // Copia gli elementi ordinati nell'array originale
    memcpy(base, tmp, nitems * sizeof(void *));
    free(tmp); // Libera la memoria temporanea
}

// Funzione principale del merge sort
void merge_sort(void **base, size_t nitems, int (*compar)(const void *, const void*, enum SortType), enum SortType sortType) {
    if (nitems < 2) {
        return; // Caso base: se l'array ha meno di due elementi, è già ordinato
    }

    size_t mid = nitems / 2; // Trova la metà dell'array

    // Ordinamento ricorsivo sulla prima metà
    merge_sort(base, mid, compar, sortType);

    // Ordinamento ricorsivo sulla seconda metà
    merge_sort(base + mid, nitems - mid, compar, sortType);

    // Fusione delle due metà ordinate
    merge(base, mid, nitems, compar, sortType);
}