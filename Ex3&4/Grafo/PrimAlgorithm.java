package Grafo;

import java.util.*;

public class PrimAlgorithm {

    public static <T> Collection<Edge<T>> minimumSpanningForest(Graph<T> graph) {
        Set<T> visited = new HashSet<>();
        List<Edge<T>> mstEdges = new ArrayList<>();
        PriorityQueue<Edge<T>> minHeap = new PriorityQueue<>(Comparator.comparingDouble(Edge::getWeight));

        for (T startNode : graph.getNodes()) {
            if (!visited.contains(startNode)) {
                visit(graph, startNode, visited, minHeap, mstEdges);
            }
        }
        return mstEdges;
    }

    private static <T> void visit(Graph<T> graph, T startNode, Set<T> visited, PriorityQueue<Edge<T>> minHeap, List<Edge<T>> mstEdges) {
        visited.add(startNode);
        addEdges(graph, startNode, visited, minHeap);

        while (!minHeap.isEmpty()) {
            Edge<T> edge = minHeap.poll();
            T destination = edge.getDestination();

            if (!visited.contains(destination)) {
                visited.add(destination);
                mstEdges.add(edge);
                addEdges(graph, destination, visited, minHeap);
            }
        }
    }

    private static <T> void addEdges(Graph<T> graph, T node, Set<T> visited, PriorityQueue<Edge<T>> minHeap) {
        for (Edge<T> edge : graph.getAdjacentEdges(node)) {
            if (!visited.contains(edge.getDestination())) {
                minHeap.add(edge);
            }
        }
    }
}
