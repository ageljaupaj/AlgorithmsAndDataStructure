package Grafo;

import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;

public class GraphFromCSV {
    public static Graph<String> buildGraphFromCSV(String filePath) throws IOException {
        Graph<String> graph = new Graph<>(false, true);

        try (BufferedReader reader = new BufferedReader(new FileReader(filePath))) {
            String line;
            while ((line = reader.readLine()) != null) {
                String[] parts = line.split(",");
                String source = parts[0].trim();
                String destination = parts[1].trim();
                double distance = Double.parseDouble(parts[2].trim());
                System.out.println("Adding edge: " + source + " -> " + destination + " with distance " + distance);
                graph.addEdge(source, destination, distance);
            }
        }

        return graph;
    }
}

