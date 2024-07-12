package Priority;

import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import java.util.Comparator;

import static org.junit.jupiter.api.Assertions.*;

public class PriorityQueueTest {

    private PriorityQueue<Integer> pq;

    @BeforeEach
    public void setUp() {
        pq = new PriorityQueue<>(Comparator.naturalOrder());
    }

    @Test
    public void testIsEmpty() {
        assertTrue(pq.isEmpty(), "PriorityQueue should be empty initially.");
        pq.insert(10);
        assertFalse(pq.isEmpty(), "PriorityQueue should not be empty after inserting an element.");
    }

    @Test
    public void testInsertAndGetMin() {
        pq.insert(5);
        pq.insert(3);
        pq.insert(8);
        pq.insert(1);

        assertEquals(1, pq.getMin(), "The minimum element should be 1.");
    }

    @Test
    public void testRemoveMin() {
        pq.insert(5);
        pq.insert(3);
        pq.insert(8);
        pq.insert(1);

        assertEquals(1, pq.removeMin(), "Removed element should be 1.");
        assertEquals(3, pq.getMin(), "The new minimum element should be 3.");
    }

    @Test
    public void testContains() {
        pq.insert(5);
        pq.insert(3);

        assertTrue(pq.contains(3), "PriorityQueue should contain 3.");
        assertFalse(pq.contains(7), "PriorityQueue should not contain 7.");
    }

    @Test
    public void testRemoveElement() {
        pq.insert(5);
        pq.insert(3);
        pq.insert(8);
        pq.insert(1);

        assertTrue(pq.remove(3), "Removing 3 should return true.");
        assertFalse(pq.contains(3), "PriorityQueue should not contain 3 after removal.");
    }

    @Test
    public void testGetMinFromEmptyQueue() {
        IllegalStateException thrown = assertThrows(
                IllegalStateException.class,
                () -> pq.getMin(),
                "Expected getMin() to throw, but it didn't"
        );

        assertTrue(thrown.getMessage().contains("Heap is empty"));
    }

    @Test
    public void testRemoveMinFromEmptyQueue() {
        IllegalStateException thrown = assertThrows(
                IllegalStateException.class,
                () -> pq.removeMin(),
                "Expected removeMin() to throw, but it didn't"
        );

        assertTrue(thrown.getMessage().contains("Heap is empty"));
    }

    @Test
    public void testRemoveElementNotPresent() {
        pq.insert(5);
        pq.insert(3);
        pq.insert(8);

        assertFalse(pq.remove(10), "Removing 10 (not present) should return false.");
    }
}