package Grafo;

import java.util.*;

public class Graph<T> {
    private final Map<T, List<Edge<T>>> adjacencyList;
    private final boolean isDirected;
    private final boolean isWeighted;

    public Graph(boolean isDirected, boolean isWeighted) {
        this.adjacencyList = new HashMap<>();
        this.isDirected = isDirected;
        this.isWeighted = isWeighted;
    }

    public void addNode(T node) {
        adjacencyList.putIfAbsent(node, new ArrayList<>());
    }

    public void addEdge(T source, T destination, double weight) {
        addNode(source);
        addNode(destination);
        adjacencyList.get(source).add(new Edge<>(source, destination, weight));
        if (!isDirected) {
            adjacencyList.get(destination).add(new Edge<>(destination, source, weight));
        }
    }

    public boolean isDirected() {
        return isDirected;
    }

    public boolean isWeighted() {
        return isWeighted;
    }

    public boolean containsNode(T node) {
        return adjacencyList.containsKey(node);
    }

    public boolean containsEdge(T source, T destination) {
        if (!containsNode(source)) {
            return false;
        }
        return adjacencyList.get(source).stream()
                .anyMatch(edge -> edge.getDestination().equals(destination));
    }

    public void removeNode(T node) {
        adjacencyList.remove(node);
        adjacencyList.values().forEach(edges -> edges.removeIf(edge -> edge.getDestination().equals(node)));
    }

    public void removeEdge(T source, T destination) {
        if (containsNode(source)) {
            adjacencyList.get(source).removeIf(edge -> edge.getDestination().equals(destination));
        }
        if (!isDirected && containsNode(destination)) {
            adjacencyList.get(destination).removeIf(edge -> edge.getDestination().equals(source));
        }
    }

    public int numNodes() {
        return adjacencyList.size();
    }

    public int numEdges() {
        int count = 0;
        for (List<Edge<T>> edges : adjacencyList.values()) {
            count += edges.size();
        }
        return isDirected ? count : count / 2;
    }

    public Set<T> getNodes() {
        return adjacencyList.keySet();
    }

    public List<Edge<T>> getEdges() {
        List<Edge<T>> edges = new ArrayList<>();
        for (List<Edge<T>> edgeList : adjacencyList.values()) {
            edges.addAll(edgeList);
        }
        return edges;
    }

    public List<Edge<T>> getAdjacentEdges(T node) {
        return adjacencyList.getOrDefault(node, Collections.emptyList());
    }

    public Double getEdgeWeight(T source, T destination) {
        if (containsEdge(source, destination)) {
            for (Edge<T> edge : adjacencyList.get(source)) {
                if (edge.getDestination().equals(destination)) {
                    return edge.getWeight();
                }
            }
        }
        return null;
    }

    @Override
    public String toString() {
        StringBuilder sb = new StringBuilder();
        for (T node : adjacencyList.keySet()) {
            sb.append(node).append(" -> ");
            for (Edge<T> edge : adjacencyList.get(node)) {
                sb.append(edge).append(" ");
            }
            sb.append("\n");
        }
        return sb.toString();
    }
}
