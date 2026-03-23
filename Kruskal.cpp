#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

// Definición de una arista
struct Edge {
	int src, dest, weight, vertexCost;
};

// Función de comparación para ordenar las aristas por su COSTO TOTAL
bool compareEdges(const Edge &a, const Edge &b) {
	return (a.weight + a.vertexCost) < (b.weight + b.vertexCost);
}

class Graph {
	int V;
	vector<Edge> edges;

public:
	Graph(int vertices) : V(vertices) {}

	// Función para agregar una arista al grafo
	void addEdge(int src, int dest, int weight, int vertexCost) {
		Edge edge = {src, dest, weight, vertexCost};
		edges.push_back(edge);
	}

	// Función para encontrar el subconjunto de un elemento 'i' (Con Path Compression)
	int find(vector<int> &parent, int i) {
		if (parent[i] == -1)
			return i;
		// Optimización: actualiza al padre directamente para futuras búsquedas O(1)
		return parent[i] = find(parent, parent[i]);
	}

	// Función para unir dos subconjuntos en uno solo
	void Union(vector<int> &parent, int x, int y) {
		int xset = find(parent, x);
		int yset = find(parent, y);
		parent[xset] = yset;
	}

	// Función principal para encontrar el árbol de expansión mínima usando Kruskal
	void KruskalMST() {
		vector<int> parent(V, -1);

		int totalCost = 0; // Costo total del árbol de expansión mínima

		// Ordenar todas las aristas en orden no decreciente de COSTO TOTAL
		sort(edges.begin(), edges.end(), compareEdges);

		// Conjunto de aristas que se usarán para formar el árbol de expansión mínima
		vector<Edge> selectedEdges;

		// Recorrer las aristas ya ordenadas
		for (Edge& edge : edges) {
			int x = find(parent, edge.src);
			int y = find(parent, edge.dest);

			// Si agregar esta arista no causa un ciclo, la agregamos al resultado final
			if (x != y) {
				selectedEdges.push_back(edge);
				Union(parent, x, y);
				totalCost += edge.weight + edge.vertexCost; // Sumar costo real
			}
		}

		// Mostrar el árbol de expansión mínima y su costo total
		cout << "Aristas del arbol de expansion minima: " << endl;
		for (auto edge : selectedEdges) {
			cout << edge.src << " - " << edge.dest << " - Peso: " << edge.weight << " - Costo del vertice: " << edge.vertexCost << endl;
		}
		cout << "Costo total del arbol de expansion minima: " << totalCost << endl;
	}
};

int main() {
	ifstream inputFile("grafo.txt");
	if (!inputFile.is_open()) {
		cout << "No se pudo abrir el archivo de entrada." << endl;
		return 1;
	}

	int numVertices;
	inputFile >> numVertices;

	Graph graph(numVertices);

	int src, dest, weight, vertexCost;
	while (inputFile >> src >> dest >> weight >> vertexCost) {
		graph.addEdge(src, dest, weight, vertexCost);
	}

	inputFile.close();

	// Encontrar el árbol de expansión mínima
	graph.KruskalMST();

	return 0;
}
