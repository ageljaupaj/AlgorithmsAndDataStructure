#include "../test/unity.h"
#include <string.h>
#include <stdlib.h>
#include "qSortCD.h"

// Funzione che verifica se l'array è ordinato secondo il tipo specificato
unsigned int is_ordered(void **base, size_t nitems, int (*compar)(const void *, const void*, enum SortType), enum SortType sortType);

void setUp(void) {
    // Setup per ogni test, se necessario
}

void tearDown(void) {
    // Pulizia dopo ogni test, se necessaria
}

// Test per ordinare un array di righe di tipo intero
void test_OrderByInteger(void) {
    // Alloca un array di righe
    Row **intRows = malloc(2 * sizeof(Row *));
    Row row1 = {1, "abc", 3, 1.5};
    Row row2 = {2, "def", 2, 2.5};
    
    intRows[0] = malloc(sizeof(Row));
    intRows[1] = malloc(sizeof(Row));
    
    // Copia i dati nelle righe
    memcpy(intRows[0], &row1, sizeof(Row));
    memcpy(intRows[1], &row2, sizeof(Row));

    // Ordina l'array di righe usando il quick_sort
    quick_sort((void **)intRows, 2, compareRows, INT);
    
    // Verifica che l'array sia ordinato correttamente
    TEST_ASSERT_EQUAL_INT(1, is_ordered((void **)intRows, 2, compareRows, INT));
}

// Test per ordinare un array di righe di tipo stringa
void test_OrderByString(void) {
    // Alloca un array di righe
    Row **intRows = malloc(2 * sizeof(Row *));
    Row row1 = {1, "zbc", 3, 1.5};
    Row row2 = {2, "def", 2, 2.5};
    
    intRows[0] = malloc(sizeof(Row));
    intRows[1] = malloc(sizeof(Row));
    
    // Copia i dati nelle righe
    memcpy(intRows[0], &row1, sizeof(Row));
    memcpy(intRows[1], &row2, sizeof(Row));

    // Ordina l'array di righe usando il quick_sort
    quick_sort((void **)intRows, 2, compareRows, STRING);
    
    // Verifica che l'array sia ordinato correttamente
    TEST_ASSERT_EQUAL_INT(1, is_ordered((void **)intRows, 2, compareRows, INT));
}

// Test per ordinare un array di righe di tipo float
void test_OrderByFloat(void) {
    // Alloca un array di righe
    Row **intRows = malloc(2 * sizeof(Row *));
    Row row1 = {1, "abc", 3, 4.5};
    Row row2 = {2, "def", 2, 2.5};
    
    intRows[0] = malloc(sizeof(Row));
    intRows[1] = malloc(sizeof(Row));
    
    // Copia i dati nelle righe
    memcpy(intRows[0], &row1, sizeof(Row));
    memcpy(intRows[1], &row2, sizeof(Row));

    // Ordina l'array di righe usando il quick_sort
    quick_sort((void **)intRows, 2, compareRows, FLOAT);
    
    // Verifica che l'array sia ordinato correttamente
    TEST_ASSERT_EQUAL_INT(1, is_ordered((void **)intRows, 2, compareRows, INT));
}

// Test per un array vuoto
void test_Empty(void) {
    // Alloca un array vuoto
    Row **intRows = malloc(0 * sizeof(Row *)); 
    
    // Esegue il quick_sort su un array vuoto
    quick_sort((void **)intRows, 0, compareRows, FLOAT);
    
    // Verifica che l'array vuoto sia considerato ordinato
    TEST_ASSERT_EQUAL_INT(1, is_ordered((void **)intRows, 0, compareRows, INT));
    
    // Libera la memoria allocata
    free(intRows); 
}

// Test per un array con una sola riga
void test_OneRow(void) {
    // Alloca un array con una sola riga
    Row **intRows = malloc(1 * sizeof(Row *));
    Row row1 = {1, "abc", 3, 4.5};
    
    intRows[0] = malloc(sizeof(Row));
    
    // Copia i dati nella riga
    memcpy(intRows[0], &row1, sizeof(Row));
    
    // Ordina l'array con una sola riga
    quick_sort((void **)intRows, 1, compareRows, FLOAT);
    
    // Verifica che l'array con una sola riga sia considerato ordinato
    TEST_ASSERT_EQUAL_INT(1, is_ordered((void **)intRows, 1, compareRows, INT));
    
    // Libera la memoria allocata
    free(intRows[0]); 
    free(intRows);    
}

// Funzione per verificare se l'array è ordinato
unsigned int is_ordered(void **base, size_t nitems, int (*compar)(const void *, const void*, enum SortType), enum SortType sortType) {
    unsigned int is_ordered = 1; // Assume che l'array sia ordinato
    size_t i = 1; // Inizia dal secondo elemento

    // Scorre l'array e verifica se ogni elemento è minore o uguale al successivo
    while (i < nitems && is_ordered == 1) {
        void *left = base[i - 1];
        void *right = base[i];
        
        // Se l'elemento precedente è maggiore di quello successivo, l'array non è ordinato
        if (compar(&left, &right, sortType) > 0) {
            is_ordered = 0;
        }
        i++; // Passa al prossimo elemento
    }
    return is_ordered; // Ritorna 1 se ordinato, altrimenti 0
}

// Funzione principale per eseguire i test
int main(void) {
    UNITY_BEGIN(); // Inizia la libreria di test Unity
    
    // Esegue i test
    RUN_TEST(test_OrderByInteger);
    RUN_TEST(test_OrderByString);
    RUN_TEST(test_OrderByFloat);
    RUN_TEST(test_Empty);
    RUN_TEST(test_OneRow);
    
    return UNITY_END(); // Termina i test e restituisce il risultato
}

