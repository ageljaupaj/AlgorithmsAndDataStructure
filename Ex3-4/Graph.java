import java.util.*;

public class Graph<T> {
    // Mappa che rappresenta la lista di adiacenza del grafo
    private final Map<T, List<Edge<T>>> adjacencyList;
    // Variabili che indicano se il grafo è diretto e/o ponderato
    private final boolean isDirected;
    private final boolean isWeighted;

    // Costruttore del grafo che accetta se il grafo è diretto e ponderato
    public Graph(boolean isDirected, boolean isWeighted) {
        this.adjacencyList = new HashMap<>();
        this.isDirected = isDirected;
        this.isWeighted = isWeighted;
    }

    // Aggiunge un nodo al grafo (se non esiste già)
    public void addNode(T node) {
        adjacencyList.putIfAbsent(node, new ArrayList<>());
    }

    // Aggiunge un arco tra due nodi con un peso specificato
    public void addEdge(T source, T destination, double weight) {
        addNode(source);  // Aggiungi il nodo di origine se non esiste
        addNode(destination);  // Aggiungi il nodo di destinazione se non esiste
        adjacencyList.get(source).add(new Edge<>(source, destination, weight));
        // Se il grafo non è diretto, aggiungi l'arco anche al nodo di destinazione
        if (!isDirected) {
            adjacencyList.get(destination).add(new Edge<>(destination, source, weight));
        }
    }

    // Restituisce true se il grafo è diretto, false altrimenti
    public boolean isDirected() {
        return isDirected;
    }

    // Restituisce true se il grafo è ponderato, false altrimenti
    public boolean isWeighted() {
        return isWeighted;
    }

    // Verifica se il grafo contiene un determinato nodo
    public boolean containsNode(T node) {
        return adjacencyList.containsKey(node);
    }

    // Verifica se esiste un arco tra due nodi specifici
    public boolean containsEdge(T source, T destination) {
        if (!containsNode(source)) {
            return false;
        }
        // Controlla se tra gli archi del nodo di origine esiste un arco verso la destinazione
        return adjacencyList.get(source).stream()
                .anyMatch(edge -> edge.getDestination().equals(destination));
    }

    // Rimuove un nodo e tutti gli archi ad esso associati
    public void removeNode(T node) {
        adjacencyList.remove(node);
        // Rimuove gli archi in cui il nodo è il destino
        adjacencyList.values().forEach(edges -> edges.removeIf(edge -> edge.getDestination().equals(node)));
    }

    // Rimuove un arco tra due nodi
    public void removeEdge(T source, T destination) {
        if (containsNode(source)) {
            // Rimuove l'arco dal nodo di origine
            adjacencyList.get(source).removeIf(edge -> edge.getDestination().equals(destination));
        }
        // Se il grafo non è diretto, rimuove l'arco anche dal nodo di destinazione
        if (!isDirected && containsNode(destination)) {
            adjacencyList.get(destination).removeIf(edge -> edge.getDestination().equals(source));
        }
    }

    // Restituisce il numero di nodi nel grafo
    public int numNodes() {
        return adjacencyList.size();
    }

    // Restituisce il numero di archi nel grafo
    public int numEdges() {
        int count = 0;
        // Conta tutti gli archi del grafo
        for (List<Edge<T>> edges : adjacencyList.values()) {
            count += edges.size();
        }
        // Se il grafo non è diretto, divide il conteggio per 2 per evitare il doppio conteggio degli archi
        return isDirected ? count : count / 2;
    }

    // Restituisce l'insieme dei nodi del grafo
    public Set<T> getNodes() {
        return adjacencyList.keySet();
    }

    // Restituisce tutti gli archi del grafo
    public List<Edge<T>> getEdges() {
        List<Edge<T>> edges = new ArrayList<>();
        // Aggiunge tutti gli archi di ogni nodo alla lista degli archi
        for (List<Edge<T>> edgeList : adjacencyList.values()) {
            edges.addAll(edgeList);
        }
        return edges;
    }

    // Restituisce gli archi adiacenti a un dato nodo
    public List<Edge<T>> getAdjacentEdges(T node) {
        return adjacencyList.getOrDefault(node, Collections.emptyList());
    }

    // Restituisce il peso di un arco tra due nodi
    public Double getEdgeWeight(T source, T destination) {
        if (containsEdge(source, destination)) {
            // Cerca l'arco tra i due nodi e restituisce il suo peso
            for (Edge<T> edge : adjacencyList.get(source)) {
                if (edge.getDestination().equals(destination)) {
                    return edge.getWeight();
                }
            }
        }
        return null;  // Se l'arco non esiste, restituisce null
    }

    // Metodo per stampare il grafo in un formato leggibile
    @Override
    public String toString() {
        StringBuilder sb = new StringBuilder();
        for (T node : adjacencyList.keySet()) {
            sb.append(node).append(" -> ");
            // Aggiungi gli archi adiacenti per ogni nodo
            for (Edge<T> edge : adjacencyList.get(node)) {
                sb.append(edge).append(" ");
            }
            sb.append("\n");
        }
        return sb.toString();
    }
}