import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import java.io.IOException;
import java.util.Collection;

import static org.junit.jupiter.api.Assertions.*;

public class GraphTest {

    private Graph<String> graph;

    // Metodo che viene eseguito prima di ogni test, per configurare lo stato iniziale del grafo
    @BeforeEach
    public void setUp() {
        // Inizializza il grafo non diretto e ponderato
        graph = new Graph<>(false, true);
        // Aggiunge alcuni archi con pesi
        graph.addEdge("A", "B", 1.0);
        graph.addEdge("A", "C", 2.0);
        graph.addEdge("B", "C", 1.5);
        graph.addEdge("C", "D", 3.0);
    }

    // Testa l'aggiunta di un nodo al grafo
    @Test
    public void testAddNode() {
        graph.addNode("E");
        // Verifica che il nodo "E" sia stato aggiunto correttamente
        assertTrue(graph.containsNode("E"));
    }

    // Testa l'aggiunta di un arco al grafo
    @Test
    public void testAddEdge() {
        // Verifica che l'arco tra "A" e "B" (e viceversa, dato che il grafo non è diretto) esista
        assertTrue(graph.containsEdge("A", "B"));
        assertTrue(graph.containsEdge("B", "A"));
        // Verifica il numero di nodi e archi
        assertEquals(4, graph.numNodes());
        assertEquals(4, graph.numEdges());
    }

    // Testa la rimozione di un nodo dal grafo
    @Test
    public void testRemoveNode() {
        graph.removeNode("A");
        // Verifica che il nodo "A" e gli archi associati siano stati rimossi
        assertFalse(graph.containsNode("A"));
        assertFalse(graph.containsEdge("A", "B"));
        assertFalse(graph.containsEdge("A", "C"));
    }

    // Testa la rimozione di un arco dal grafo
    @Test
    public void testRemoveEdge() {
        graph.removeEdge("A", "B");
        // Verifica che l'arco tra "A" e "B" (e viceversa) sia stato rimosso
        assertFalse(graph.containsEdge("A", "B"));
        assertFalse(graph.containsEdge("B", "A"));
    }

    // Testa il calcolo dell'albero di copertura minimo (MST) usando l'algoritmo di Prim
    @Test
    public void testMinimumSpanningForest() {
        // Calcola l'MST del grafo
        Collection<Edge<String>> mst = PrimAlgorithm.minimumSpanningForest(graph);
        // Verifica che l'MST contenga 3 archi (dato che ci sono 4 nodi e l'MST avrà sempre n-1 archi)
        assertEquals(3, mst.size());
        // Verifica che il peso totale dell'MST sia corretto (5.5)
        double totalWeight = mst.stream().mapToDouble(Edge::getWeight).sum();
        assertEquals(5.5, totalWeight, 0.01);
    }

    // Testa la costruzione di un grafo da un file CSV
    @Test
    public void testGraphFromCSV() throws IOException {
        // Costruisce un grafo a partire da un file CSV
        Graph<String> csvGraph = GraphFromCSV.buildGraphFromCSV("/Users/agel/IdeaProjects/algor/italian_dist_graph.csv");
        // Verifica che il grafo non sia nullo
        assertNotNull(csvGraph);
        // Verifica che il nodo "monti" esista nel grafo
        assertTrue(csvGraph.containsNode("monti"));
        // Verifica che esista un arco tra "logna" e "roccaporena"
        assertTrue(csvGraph.containsEdge("logna", "roccaporena"));
    }

    // Testa la corretta rappresentazione del grafo come stringa
    @Test
    public void testGraphToString() {
        // Ottiene la rappresentazione stringa del grafo
        String graphString = graph.toString();
        // Verifica che la stringa contenga la rappresentazione corretta degli archi
        assertTrue(graphString.contains("A -> (A -> B, 1.00) (A -> C, 2.00)"));
        assertTrue(graphString.contains("B -> (B -> A, 1.00) (B -> C, 1.50)"));
    }

    // Testa il calcolo del peso totale dell'MST a partire da un file CSV
    @Test
    public void testTotalWeightOfMSTFromCSV() throws IOException {
        // Costruisce un grafo a partire da un file CSV
        Graph<String> csvGraph = GraphFromCSV.buildGraphFromCSV("/Users/agel/IdeaProjects/algor/italian_dist_graph.csv");
        // Calcola l'MST del grafo
        Collection<Edge<String>> mst = PrimAlgorithm.minimumSpanningForest(csvGraph);
        // Calcola il peso totale dell'MST (diviso per 1000)
        double totalWeight = mst.stream().mapToDouble(Edge::getWeight).sum() / 1000;
        System.out.println("Peso complessivo del MST: " + totalWeight);
        // Verifica che il peso totale dell'MST sia corretto (approssimato a 0.01)
        assertEquals(89939.91258557331, totalWeight, 0.01);
    }
}

