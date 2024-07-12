package Grafo;

import java.io.IOException;
import java.util.Collection;

public class Main {
    public static void main(String[] args) {
        try {
            Graph<String> graph = GraphFromCSV.buildGraphFromCSV("/Users/agel/IdeaProjects/algor/italian_dist_graph.csv");
            Collection<Edge<String>> mst = PrimAlgorithm.minimumSpanningForest(graph);
            mst.forEach(edge -> System.out.println(edge));
            double totalWeight = mst.stream().mapToDouble(Edge::getWeight).sum()/1000;
            System.out.printf("Peso complessivo del MST: %.2f km%n", totalWeight);
        } catch (IOException e) {
            e.printStackTrace();
        }
    }
}