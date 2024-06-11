package Grafo;

import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import java.io.IOException;
import java.util.Collection;

import static org.junit.jupiter.api.Assertions.*;

public class GraphTest {

    private Graph<String> graph;

    @BeforeEach
    public void setUp() {
        graph = new Graph<>(false, true);
        graph.addEdge("A", "B", 1.0);
        graph.addEdge("A", "C", 2.0);
        graph.addEdge("B", "C", 1.5);
        graph.addEdge("C", "D", 3.0);
    }

    @Test
    public void testAddNode() {
        graph.addNode("E");
        assertTrue(graph.containsNode("E"));
    }

    @Test
    public void testAddEdge() {
        assertTrue(graph.containsEdge("A", "B"));
        assertTrue(graph.containsEdge("B", "A"));
        assertEquals(4, graph.numNodes());
        assertEquals(4, graph.numEdges());
    }

    @Test
    public void testRemoveNode() {
        graph.removeNode("A");
        assertFalse(graph.containsNode("A"));
        assertFalse(graph.containsEdge("A", "B"));
        assertFalse(graph.containsEdge("A", "C"));
    }

    @Test
    public void testRemoveEdge() {
        graph.removeEdge("A", "B");
        assertFalse(graph.containsEdge("A", "B"));
        assertFalse(graph.containsEdge("B", "A"));
    }

    @Test
    public void testMinimumSpanningForest() {
        Collection<Edge<String>> mst = PrimAlgorithm.minimumSpanningForest(graph);
        assertEquals(3, mst.size());
        double totalWeight = mst.stream().mapToDouble(Edge::getWeight).sum();
        assertEquals(5.5, totalWeight, 0.01);
    }

    @Test
    public void testGraphFromCSV() throws IOException {
        Graph<String> csvGraph = GraphFromCSV.buildGraphFromCSV("/Users/agel/IdeaProjects/algor/italian_dist_graph.csv");
        assertNotNull(csvGraph);
        assertTrue(csvGraph.containsNode("monti"));
        assertTrue(csvGraph.containsEdge("logna", "roccaporena"));
    }

    @Test
    public void testGraphToString() {
        String graphString = graph.toString();
        assertTrue(graphString.contains("A -> (A -> B, 1.00) (A -> C, 2.00)"));
        assertTrue(graphString.contains("B -> (B -> A, 1.00) (B -> C, 1.50)"));
    }

    @Test
    public void testTotalWeightOfMSTFromCSV() throws IOException {
        Graph<String> csvGraph = GraphFromCSV.buildGraphFromCSV("/Users/agel/IdeaProjects/algor/italian_dist_graph.csv");
        Collection<Edge<String>> mst = PrimAlgorithm.minimumSpanningForest(csvGraph);
        double totalWeight = mst.stream().mapToDouble(Edge::getWeight).sum()/1000;
        System.out.println("Peso complessivo del MST: " + totalWeight);
        assertEquals(89939.91258557331, totalWeight, 0.01);
    }
}
