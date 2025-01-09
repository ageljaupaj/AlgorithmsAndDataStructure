#include "../test/unity.h"
#include <string.h>
#include <stdlib.h>
#include "mergeSort.h"

// Funzione per verificare se l'array è ordinato
unsigned int is_ordered(void **base, size_t nitems, int (*compar)(const void *, const void*, enum SortType), enum SortType sortType);

void setUp(void) {
    // Setup per i test (in questo caso vuoto)
}

void tearDown(void) {
    // Cleanup per i test (in questo caso vuoto)
}

// Testa l'ordinamento per tipo INT
void test_OrderByInteger(void) {
    Row **intRows = malloc(2 * sizeof(Row *));
    Row row1 = {1, "abc", 3, 1.5};
    Row row2 = {2, "def", 2, 2.5};
    intRows[0] = malloc(sizeof(Row));
    intRows[1] = malloc(sizeof(Row));
    memcpy(intRows[0], &row1, sizeof(Row));
    memcpy(intRows[1], &row2, sizeof(Row));
    merge_sort((void **)intRows, 2, compareRows, INT); // Ordinamento per interi
    TEST_ASSERT_EQUAL_INT(1, is_ordered((void **)intRows, 2, compareRows, INT)); // Verifica che l'array sia ordinato
}

// Testa l'ordinamento per tipo STRING
void test_OrderByString(void) {
    Row **intRows = malloc(2 * sizeof(Row *));
    Row row1 = {1, "zbc", 3, 1.5};
    Row row2 = {2, "def", 2, 2.5};
    intRows[0] = malloc(sizeof(Row));
    intRows[1] = malloc(sizeof(Row));
    memcpy(intRows[0], &row1, sizeof(Row));
    memcpy(intRows[1], &row2, sizeof(Row));
    merge_sort((void **)intRows, 2, compareRows, STRING); // Ordinamento per stringhe
    TEST_ASSERT_EQUAL_INT(1, is_ordered((void **)intRows, 2, compareRows, STRING)); // Verifica che l'array sia ordinato
}

// Testa l'ordinamento per tipo FLOAT
void test_OrderByFloat(void) {
    Row **intRows = malloc(2 * sizeof(Row *));
    Row row1 = {1, "abc", 3, 4.5};
    Row row2 = {2, "def", 2, 2.5};
    intRows[0] = malloc(sizeof(Row));
    intRows[1] = malloc(sizeof(Row));
    memcpy(intRows[0], &row1, sizeof(Row));
    memcpy(intRows[1], &row2, sizeof(Row));
    merge_sort((void **)intRows, 2, compareRows, FLOAT); // Ordinamento per float
    TEST_ASSERT_EQUAL_INT(1, is_ordered((void **)intRows, 2, compareRows, FLOAT)); // Verifica che l'array sia ordinato
}

// Testa l'ordinamento per array vuoto
void test_Empty(void) {
    Row **intRows = malloc(0 * sizeof(Row *)); 
    merge_sort((void **)intRows, 0, compareRows, FLOAT); // Ordinamento su array vuoto
    TEST_ASSERT_EQUAL_INT(1, is_ordered((void **)intRows, 0, compareRows, INT)); // Verifica che l'array vuoto sia considerato ordinato
    free(intRows); // Libera la memoria allocata
}

// Testa l'ordinamento per array con una sola riga
void test_OneRow(void) {
    Row **intRows = malloc(1 * sizeof(Row *));
    Row row1 = {1, "abc", 3, 4.5};
    intRows[0] = malloc(sizeof(Row));
    memcpy(intRows[0], &row1, sizeof(Row));
    merge_sort((void **)intRows, 1, compareRows, FLOAT); // Ordinamento su un array con una sola riga
    TEST_ASSERT_EQUAL_INT(1, is_ordered((void **)intRows, 1, compareRows, INT)); // Verifica che l'array con una sola riga sia ordinato
    free(intRows[0]); // Libera la memoria
    free(intRows); // Libera la memoria
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_OrderByInteger); // Esegui il test per ordinamento per tipo INT
    RUN_TEST(test_OrderByString);  // Esegui il test per ordinamento per tipo STRING
    RUN_TEST(test_OrderByFloat);   // Esegui il test per ordinamento per tipo FLOAT
    RUN_TEST(test_Empty);          // Esegui il test per array vuoto
    RUN_TEST(test_OneRow);         // Esegui il test per array con una sola riga
    return UNITY_END();
}

// Funzione che verifica se l'array è ordinato
unsigned int is_ordered(void **base, size_t nitems, int (*compar)(const void *, const void*, enum SortType), enum SortType sortType){
    unsigned int is_ordered = 1; // Supponiamo che l'array sia ordinato
    size_t i = 1; // Inizia dal secondo elemento

    while (i < nitems && is_ordered == 1) {
        void *left = base[i - 1]; // Elemento a sinistra
        void *right = base[i];    // Elemento a destra
        
        if (compar(&left, &right, sortType) > 0) { // Se l'elemento di sinistra è maggiore di quello di destra, l'array non è ordinato
            is_ordered = 0;
        }
        i++; // Passa al prossimo elemento
    }
    return is_ordered; // Restituisce 1 se ordinato, 0 altrimenti
}