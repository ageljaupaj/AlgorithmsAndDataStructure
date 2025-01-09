import java.util.ArrayList;
import java.util.Comparator;
import java.util.HashMap;
import java.util.Map;

public class PriorityQueue<T extends Comparable<? super T>> {
    private ArrayList<T> heap;  // Heap (coda di priorità) implementata come una lista dinamica
    private Map<T, Integer> indexMap;  // Mappa per tenere traccia degli indici degli elementi nell'heap
    private Comparator<? super T> comparator;  // Comparatore per ordinare gli elementi

    // Costruttore che accetta un comparatore per determinare l'ordinamento degli elementi
    public PriorityQueue(Comparator<? super T> comparator) {
        this.heap = new ArrayList<>();
        this.indexMap = new HashMap<>();
        this.comparator = comparator;
    }

    // Verifica se l'heap è vuoto
    public boolean isEmpty() {
        return heap.isEmpty();
    }

    // Inserisce un nuovo elemento nell'heap e ripristina la proprietà dell'heap
    public void insert(T element) {
        heap.add(element);  // Aggiunge l'elemento alla fine dell'heap
        int index = heap.size() - 1;  // Indice dell'elemento appena aggiunto
        indexMap.put(element, index);  // Mappa l'elemento al suo indice
        fixHeapUp(index);  // Ripristina la proprietà dell'heap risalendo verso la radice
    }

    // Verifica se un elemento è presente nell'heap
    public boolean contains(T element) {
        return indexMap.containsKey(element);
    }

    // Ottiene il minimo elemento dell'heap (radice dell'albero)
    public T getMin() {
        if (isEmpty()) {
            throw new IllegalStateException("Heap is empty");
        }
        return heap.get(0);  // Restituisce la radice dell'heap, che è il minimo
    }

    // Rimuove e restituisce il minimo elemento dell'heap (la radice)
    public T removeMin() {
        if (isEmpty()) {
            throw new IllegalStateException("Heap is empty");
        }
        T min = heap.get(0);  // Ottiene il minimo elemento
        T lastElement = heap.remove(heap.size() - 1);  // Rimuove l'ultimo elemento
        indexMap.remove(min);  // Rimuove l'elemento minimo dalla mappa degli indici

        if (!isEmpty()) {
            heap.set(0, lastElement);  // Sposta l'ultimo elemento alla radice
            indexMap.put(lastElement, 0);  // Aggiorna l'indice dell'ultimo elemento
            fixHeapDown(0);  // Ripristina la proprietà dell'heap scendendo dall'alto
        }

        return min;  // Restituisce il minimo elemento rimosso
    }

    // Rimuove un elemento specificato dall'heap
    public boolean remove(T element) {
        Integer index = indexMap.get(element);  // Ottiene l'indice dell'elemento
        if (index == null) {
            return false;  // Se l'elemento non esiste, ritorna false
        }

        T lastElement = heap.remove(heap.size() - 1);  // Rimuove l'ultimo elemento
        indexMap.remove(element);  // Rimuove l'elemento dalla mappa degli indici

        if (index != heap.size()) {
            heap.set(index, lastElement);  // Sostituisce l'elemento rimosso con l'ultimo
            indexMap.put(lastElement, index);  // Aggiorna l'indice dell'elemento sostituito
            fixHeap(index);  // Ripristina la proprietà dell'heap
        }

        return true;  // Restituisce true se l'elemento è stato rimosso con successo
    }

    // Ripristina la proprietà dell'heap risalendo o scendendo, se necessario
    private void fixHeap(int i) {
        if (!fixHeapUp(i)) {
            fixHeapDown(i);
        }
    }

    // Ripristina la proprietà dell'heap risalendo (per garantire che il genitore sia minore)
    private boolean fixHeapUp(int i) {
        boolean movedUp = false;
        while (i > 0) {
            int parent = (i - 1) / 2;  // Calcola l'indice del genitore
            if (comparator.compare(heap.get(i), heap.get(parent)) < 0) {
                swap(i, parent);  // Scambia l'elemento con il genitore
                i = parent;  // Aggiorna l'indice
                movedUp = true;
            } else {
                break;
            }
        }
        return movedUp;
    }

    // Ripristina la proprietà dell'heap scendendo (per garantire che i figli siano maggiori)
    private void fixHeapDown(int i) {
        int size = heap.size();
        while (i < size) {
            int left = 2 * i + 1;  // Indice del figlio sinistro
            int right = 2 * i + 2;  // Indice del figlio destro
            int smallest = i;  // Assume che l'elemento corrente sia il più piccolo

            if (left < size && comparator.compare(heap.get(left), heap.get(smallest)) < 0) {
                smallest = left;  // Il figlio sinistro è più piccolo
            }

            if (right < size && comparator.compare(heap.get(right), heap.get(smallest)) < 0) {
                smallest = right;  // Il figlio destro è più piccolo
            }

            if (smallest != i) {
                swap(i, smallest);  // Scambia l'elemento con il più piccolo figlio
                i = smallest;  // Aggiorna l'indice
            } else {
                break;
            }
        }
    }

    // Scambia due elementi nell'heap e aggiorna gli indici nella mappa
    private void swap(int i, int j) {
        T temp = heap.get(i);
        heap.set(i, heap.get(j));
        heap.set(j, temp);

        indexMap.put(heap.get(i), i);  // Aggiorna l'indice dell'elemento scambiato
        indexMap.put(heap.get(j), j);  // Aggiorna l'indice dell'altro elemento scambiato
    }

    // Metodo main per testare la PriorityQueue
    public static void main(String[] args) {
        PriorityQueue<Integer> pq = new PriorityQueue<>(Comparator.naturalOrder());  // Coda di priorità che ordina in ordine crescente
        pq.insert(5);  // Inserisce 5
        pq.insert(3);  // Inserisce 3
        pq.insert(8);  // Inserisce 8
        pq.insert(1);  // Inserisce 1

        System.out.println("Minimo: " + pq.getMin());  // Stampa il minimo (1)
        System.out.println("Rimuovi minimo: " + pq.removeMin());  // Rimuove il minimo (1)
        System.out.println("Minimo dopo rimozione: " + pq.getMin());  // Stampa il nuovo minimo (3)

        System.out.println("Contiene 3: " + pq.contains(3));  // Verifica se contiene 3 (true)
        pq.remove(3);  // Rimuove 3
        System.out.println("Contiene 3 dopo rimozione: " + pq.contains(3));  // Verifica se contiene 3 (false)
    }
}