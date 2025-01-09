import java.util.*;

public class PrimAlgorithm {

    // Metodo principale che restituisce l'albero di copertura minimo (MST)
    public static <T> Collection<Edge<T>> minimumSpanningForest(Graph<T> graph) {
        // Insieme per tenere traccia dei nodi visitati
        Set<T> visited = new HashSet<>();
        // Lista per memorizzare gli archi dell'MST
        List<Edge<T>> mstEdges = new ArrayList<>();
        // Coda di priorità per scegliere sempre l'arco con il peso minimo
        PriorityQueue<Edge<T>> minHeap = new PriorityQueue<>(Comparator.comparingDouble(Edge::getWeight));

        // Itera su tutti i nodi nel grafo
        for (T startNode : graph.getNodes()) {
            // Se il nodo non è stato visitato, esegui il processo di visita
            if (!visited.contains(startNode)) {
                visit(graph, startNode, visited, minHeap, mstEdges);
            }
        }
        return mstEdges; // Ritorna l'insieme degli archi dell'MST
    }

    // Metodo ricorsivo che visita i nodi partendo da un nodo iniziale
    private static <T> void visit(Graph<T> graph, T startNode, Set<T> visited, PriorityQueue<Edge<T>> minHeap, List<Edge<T>> mstEdges) {
        // Aggiungi il nodo alla lista dei visitati
        visited.add(startNode);
        // Aggiungi gli archi adiacenti al nodo corrente nella coda di priorità
        addEdges(graph, startNode, visited, minHeap);

        // Continua a rimuovere l'arco con il peso minimo dalla coda
        while (!minHeap.isEmpty()) {
            Edge<T> edge = minHeap.poll();
            T destination = edge.getDestination();

            // Se il nodo di destinazione non è stato visitato
            if (!visited.contains(destination)) {
                // Aggiungi il nodo di destinazione alla lista dei visitati
                visited.add(destination);
                // Aggiungi l'arco all'MST
                mstEdges.add(edge);
                // Aggiungi gli archi adiacenti al nodo di destinazione nella coda di priorità
                addEdges(graph, destination, visited, minHeap);
            }
        }
    }

    // Aggiunge gli archi adiacenti a un nodo nella coda di priorità
    private static <T> void addEdges(Graph<T> graph, T node, Set<T> visited, PriorityQueue<Edge<T>> minHeap) {
        // Aggiungi tutti gli archi adiacenti al nodo se non sono stati visitati
        for (Edge<T> edge : graph.getAdjacentEdges(node)) {
            if (!visited.contains(edge.getDestination())) {
                minHeap.add(edge); // Aggiungi l'arco nella coda di priorità
            }
        }
    }
}