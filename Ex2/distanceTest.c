#include "../test/unity.h"
#include <string.h>
#include <stdlib.h>
#include "editDistance.h"

// Funzioni setup e teardown vuote, necessarie per Unity
void setUp(void) {
}

void tearDown(void) {
}

// Test per i casi di stringhe vuote
void test_Empty(void) {
    TEST_ASSERT_EQUAL_INT(0, edit_distance("", ""));         // Entrambe vuote, distanza 0
    TEST_ASSERT_EQUAL_INT(5, edit_distance("hello", ""));    // Una stringa vuota, distanza = lunghezza dell'altra
    TEST_ASSERT_EQUAL_INT(5, edit_distance("", "world"));    // Come sopra
}

// Test per casi generici di distanza di editing
void test_editDistance(void) {
    TEST_ASSERT_EQUAL_INT(3, edit_distance("kitten", "sitting"));  // Cambi, aggiunte, sostituzioni
    TEST_ASSERT_EQUAL_INT(1, edit_distance("flaw", "flaws"));      // Una lettera aggiunta
    TEST_ASSERT_EQUAL_INT(2, edit_distance("gumbo", "gambol"));    // Due cambi
    TEST_ASSERT_EQUAL_INT(0, edit_distance("book", "book"));       // Nessuna differenza
    TEST_ASSERT_EQUAL_INT(5, edit_distance("intention", "execution")); // Cambi complessi
}

// Main per eseguire i test
int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_Empty);        // Esegue il test per stringhe vuote
    RUN_TEST(test_editDistance); // Esegue il test per distanza di editing
    return UNITY_END();          // Riporta i risultati
}
