import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import java.util.Comparator;

import static org.junit.jupiter.api.Assertions.*;

public class PriorityQueueTest {

    private PriorityQueue<Integer> pq;  // Dichiarazione della coda di priorità

    // Metodo che viene eseguito prima di ogni test per inizializzare la coda di priorità
    @BeforeEach
    public void setUp() {
        pq = new PriorityQueue<>(Comparator.naturalOrder());  // Crea una coda di priorità con ordinamento naturale
    }

    // Testa se la coda di priorità è vuota
    @Test
    public void testIsEmpty() {
        assertTrue(pq.isEmpty(), "PriorityQueue should be empty initially.");  // Verifica che la coda sia vuota inizialmente
        pq.insert(10);  // Inserisce un elemento
        assertFalse(pq.isEmpty(), "PriorityQueue should not be empty after inserting an element.");  // Verifica che la coda non sia più vuota
    }

    // Testa l'inserimento di elementi e il recupero del minimo
    @Test
    public void testInsertAndGetMin() {
        pq.insert(5);  // Inserisce 5
        pq.insert(3);  // Inserisce 3
        pq.insert(8);  // Inserisce 8
        pq.insert(1);  // Inserisce 1

        assertEquals(1, pq.getMin(), "The minimum element should be 1.");  // Verifica che il minimo sia 1
    }

    // Testa la rimozione del minimo elemento
    @Test
    public void testRemoveMin() {
        pq.insert(5);
        pq.insert(3);
        pq.insert(8);
        pq.insert(1);

        assertEquals(1, pq.removeMin(), "Removed element should be 1.");  // Rimuove il minimo (1)
        assertEquals(3, pq.getMin(), "The new minimum element should be 3.");  // Verifica che il nuovo minimo sia 3
    }

    // Testa la verifica della presenza di un elemento nella coda di priorità
    @Test
    public void testContains() {
        pq.insert(5);
        pq.insert(3);

        assertTrue(pq.contains(3), "PriorityQueue should contain 3.");  // Verifica che la coda contenga 3
        assertFalse(pq.contains(7), "PriorityQueue should not contain 7.");  // Verifica che la coda non contenga 7
    }

    // Testa la rimozione di un elemento dalla coda di priorità
    @Test
    public void testRemoveElement() {
        pq.insert(5);
        pq.insert(3);
        pq.insert(8);
        pq.insert(1);

        assertTrue(pq.remove(3), "Removing 3 should return true.");  // Verifica che rimuovere 3 restituisca true
        assertFalse(pq.contains(3), "PriorityQueue should not contain 3 after removal.");  // Verifica che 3 non sia più presente
    }

    // Testa che venga lanciata un'eccezione quando si tenta di ottenere il minimo da una coda vuota
    @Test
    public void testGetMinFromEmptyQueue() {
        IllegalStateException thrown = assertThrows(
                IllegalStateException.class,
                () -> pq.getMin(),
                "Expected getMin() to throw, but it didn't"
        );

        assertTrue(thrown.getMessage().contains("Heap is empty"));  // Verifica che l'eccezione contenga il messaggio corretto
    }

    // Testa che venga lanciata un'eccezione quando si tenta di rimuovere il minimo da una coda vuota
    @Test
    public void testRemoveMinFromEmptyQueue() {
        IllegalStateException thrown = assertThrows(
                IllegalStateException.class,
                () -> pq.removeMin(),
                "Expected removeMin() to throw, but it didn't"
        );

        assertTrue(thrown.getMessage().contains("Heap is empty"));  // Verifica che l'eccezione contenga il messaggio corretto
    }

    // Testa che la rimozione di un elemento non presente restituisca false
    @Test
    public void testRemoveElementNotPresent() {
        pq.insert(5);
        pq.insert(3);
        pq.insert(8);

        assertFalse(pq.remove(10), "Removing 10 (not present) should return false.");  // Verifica che rimuovere un elemento non presente restituisca false
    }
}
