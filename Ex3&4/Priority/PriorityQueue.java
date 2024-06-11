package Priority;

import java.util.ArrayList;
import java.util.Comparator;
import java.util.HashMap;
import java.util.Map;



public class PriorityQueue<T extends Comparable<? super T>> {
    private ArrayList<T> heap;
    private Map<T, Integer> indexMap; 
    private Comparator<? super T> comparator;

   
    public PriorityQueue(Comparator<? super T> comparator) {
        this.heap = new ArrayList<>();
        this.indexMap = new HashMap<>();
        this.comparator = comparator;
    }

    
    public boolean isEmpty() {
        return heap.isEmpty();
    }

    
    public void insert(T element) {
        heap.add(element);
        int index = heap.size() - 1;
        indexMap.put(element, index);
        fixHeapUp(index);
    }

   
    public boolean contains(T element) {
        return indexMap.containsKey(element);
    }

   
    public T getMin() {
        if (isEmpty()) {
            throw new IllegalStateException("Heap is empty");
        }
        return heap.get(0);
    }

   
    public T removeMin() {
        if (isEmpty()) {
            throw new IllegalStateException("Heap is empty");
        }
        T min = heap.get(0);
        T lastElement = heap.remove(heap.size() - 1);
        indexMap.remove(min);

        if (!isEmpty()) {
            heap.set(0, lastElement);
            indexMap.put(lastElement, 0);
            fixHeapDown(0);
        }

        return min;
    }

    
    public boolean remove(T element) {
        Integer index = indexMap.get(element);
        if (index == null) {
            return false;
        }

        T lastElement = heap.remove(heap.size() - 1);
        indexMap.remove(element);

        if (index != heap.size()) {
            heap.set(index, lastElement);
            indexMap.put(lastElement, index);
            fixHeap(index);
        }

        return true;
    }

    

   
    private void fixHeap(int i) {
        if (!fixHeapUp(i)) {
            fixHeapDown(i);
        }
    }

    private boolean fixHeapUp(int i) {
        boolean movedUp = false;
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (comparator.compare(heap.get(i), heap.get(parent)) < 0) {
                swap(i, parent);
                i = parent;
                movedUp = true;
            } else {
                break;
            }
        }
        return movedUp;
    }

    private void fixHeapDown(int i) {
        int size = heap.size();
        while (i < size) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;

            if (left < size && comparator.compare(heap.get(left), heap.get(smallest)) < 0) {
                smallest = left;
            }

            if (right < size && comparator.compare(heap.get(right), heap.get(smallest)) < 0) {
                smallest = right;
            }

            if (smallest != i) {
                swap(i, smallest);
                i = smallest;
            } else {
                break;
            }
        }
    }

    private void swap(int i, int j) {
        T temp = heap.get(i);
        heap.set(i, heap.get(j));
        heap.set(j, temp);

        indexMap.put(heap.get(i), i);
        indexMap.put(heap.get(j), j);
    }

    
    public static void main(String[] args) {
        PriorityQueue<Integer> pq = new PriorityQueue<>(Comparator.naturalOrder());
        pq.insert(5);
        pq.insert(3);
        pq.insert(8);
        pq.insert(1);

        System.out.println("Minimo: " + pq.getMin()); 
        System.out.println("Rimuovi minimo: " + pq.removeMin()); 
        System.out.println("Minimo dopo rimozione: " + pq.getMin()); 

        System.out.println("Contiene 3: " + pq.contains(3)); 
        pq.remove(3);
        System.out.println("Contiene 3 dopo rimozione: " + pq.contains(3)); 
    }
}
