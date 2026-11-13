#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

typedef struct {
    int source;
    int destination;
    int weight;
    int order;
} Edge;


// Find minimum vertex for Prim's Algorithm
int findMinVertex(int vertices, int minCost[vertices],
                  bool included[vertices]) {

    int minimum = INT_MAX;
    int minVertex = -1;

    for (int vertex = 0; vertex < vertices; ++vertex) {

        if (included[vertex] == false &&
            minCost[vertex] < minimum) {

            minimum = minCost[vertex];
            minVertex = vertex;
        }
    }

    return minVertex;
}


// Prim's Algorithm
bool primMST(int vertices, int graph[vertices][vertices],
             int tree[vertices][vertices]) {

    int parent[vertices];
    int minCost[vertices];
    bool included[vertices];

    for (int vertex = 0; vertex < vertices; ++vertex) {

        parent[vertex] = -1;
        minCost[vertex] = INT_MAX;
        included[vertex] = false;
    }

    minCost[0] = 0;

    for (int count = 0; count < vertices; ++count) {

        int currentVertex =
            findMinVertex(vertices, minCost, included);

        if (currentVertex == -1)
            return false;

        included[currentVertex] = true;

        for (int neighbor = 0; neighbor < vertices; ++neighbor) {

            if (graph[currentVertex][neighbor] != 0 &&
                included[neighbor] == false &&
                graph[currentVertex][neighbor] < minCost[neighbor]) {

                minCost[neighbor] = graph[currentVertex][neighbor];
                parent[neighbor] = currentVertex;
            }
        }
    }

    for (int i = 0; i < vertices; ++i) {
        for (int j = 0; j < vertices; ++j) {
            tree[i][j] = 0;
        }
    }

    for (int vertex = 1; vertex < vertices; ++vertex) {

        if (parent[vertex] == -1)
            return false;

        int p = parent[vertex];

        tree[p][vertex] = graph[p][vertex];
        tree[vertex][p] = graph[p][vertex];
    }

    return true;
}


// Find root for Kruskal's Algorithm
int findRoot(int parent[], int vertex) {

    if (parent[vertex] != vertex) {
        parent[vertex] = findRoot(parent, parent[vertex]);
    }

    return parent[vertex];
}


// Union operation
void unionSets(int parent[], int rank[],
               int firstVertex, int secondVertex) {

    int firstRoot = findRoot(parent, firstVertex);
    int secondRoot = findRoot(parent, secondVertex);

    if (firstRoot == secondRoot)
        return;

    if (rank[firstRoot] < rank[secondRoot]) {

        parent[firstRoot] = secondRoot;

    } else if (rank[firstRoot] > rank[secondRoot]) {

        parent[secondRoot] = firstRoot;

    } else {

        parent[secondRoot] = firstRoot;
        rank[firstRoot]++;
    }
}


// Compare edges by weight and original order
int compareEdges(const void *first, const void *second) {

    Edge *edge1 = (Edge *)first;
    Edge *edge2 = (Edge *)second;

    if (edge1->weight != edge2->weight)
        return edge1->weight - edge2->weight;

    return edge1->order - edge2->order;
}


// Kruskal's Algorithm
bool kruskal(int vertices, int edges, Edge edgeList[],
             int tree[vertices][vertices]) {

    int parent[vertices];
    int rank[vertices];

    for (int vertex = 0; vertex < vertices; ++vertex) {

        parent[vertex] = vertex;
        rank[vertex] = 0;

        for (int j = 0; j < vertices; ++j) {
            tree[vertex][j] = 0;
        }
    }

    qsort(edgeList, edges, sizeof(Edge), compareEdges);

    int selectedEdges = 0;

    for (int edge = 0; edge < edges; ++edge) {

        Edge currentEdge = edgeList[edge];

        int sourceRoot =
            findRoot(parent, currentEdge.source);

        int destinationRoot =
            findRoot(parent, currentEdge.destination);

        if (sourceRoot != destinationRoot) {

            int u = currentEdge.source;
            int v = currentEdge.destination;

            tree[u][v] = currentEdge.weight;
            tree[v][u] = currentEdge.weight;

            selectedEdges++;

            unionSets(parent, rank, u, v);
        }
    }

    return selectedEdges == vertices - 1;
}


// Find minimum distance for Dijkstra
int findMinimum(int vertices, int distance[vertices],
                bool visited[vertices]) {

    int minDistance = INT_MAX;
    int minVertex = -1;

    for (int i = 0; i < vertices; ++i) {

        if (visited[i] == false &&
            distance[i] < minDistance) {

            minDistance = distance[i];
            minVertex = i;
        }
    }

    return minVertex;
}


// Print path
void printPath(int parent[], int vertex) {

    if (parent[vertex] == -1) {

        printf("%d", vertex);
        return;
    }

    printPath(parent, parent[vertex]);

    printf(" -> %d", vertex);
}


// Dijkstra's Algorithm
void dijkstra(int vertices, int graph[vertices][vertices],
              int source, int destination) {

    int distance[vertices];
    int parent[vertices];
    bool visited[vertices];

    for (int i = 0; i < vertices; ++i) {

        distance[i] = INT_MAX;
        parent[i] = -1;
        visited[i] = false;
    }

    distance[source] = 0;

    for (int i = 0; i < vertices; ++i) {

        int currentVertex =
            findMinimum(vertices, distance, visited);

        if (currentVertex == -1)
            break;

        visited[currentVertex] = true;

        for (int j = 0; j < vertices; ++j) {

            if (graph[currentVertex][j] != 0 &&
                visited[j] == false &&
                distance[currentVertex] != INT_MAX &&
                distance[currentVertex] +
                graph[currentVertex][j] < distance[j]) {

                distance[j] =
                    distance[currentVertex] +
                    graph[currentVertex][j];

                parent[j] = currentVertex;
            }
        }
    }

    if (distance[destination] == INT_MAX) {

        printf("Not Possible\n");

    } else {

        printPath(parent, destination);

        printf(" (Cost: %d)\n", distance[destination]);
    }
}


// Find and print path in MST
void printTreePath(int vertices,
                   int tree[vertices][vertices],
                   int source, int destination) {

    int parent[vertices];
    bool visited[vertices];

    int queue[vertices];
    int front = 0, rear = 0;

    for (int i = 0; i < vertices; ++i) {

        parent[i] = -1;
        visited[i] = false;
    }

    visited[source] = true;
    queue[rear++] = source;

    while (front < rear) {

        int current = queue[front++];

        if (current == destination)
            break;

        for (int neighbor = 0; neighbor < vertices; ++neighbor) {

            if (tree[current][neighbor] != 0 &&
                visited[neighbor] == false) {

                visited[neighbor] = true;
                parent[neighbor] = current;

                queue[rear++] = neighbor;
            }
        }
    }

    if (visited[destination] == false) {

        printf("Not Possible\n");
        return;
    }

    int path[vertices];
    int count = 0;
    int current = destination;

    int totalCost = 0;

    while (current != -1) {

        path[count++] = current;
        current = parent[current];
    }

    for (int i = count - 1; i > 0; --i) {

        totalCost += tree[path[i]][path[i - 1]];
    }

    for (int i = count - 1; i >= 0; --i) {

        printf("%d", path[i]);

        if (i != 0)
            printf(" -> ");
    }

    printf(" (Cost: %d)\n", totalCost);
}


// Main function
int main(void) {

    FILE *file = fopen("graph.txt", "r");

    if (file == NULL) {

        printf("File not found!\n");
        return 1;
    }

    int vertices, edges;

    fscanf(file, "%d %d", &vertices, &edges);

    int graph[vertices][vertices];

    Edge edgeList[edges];

    for (int i = 0; i < vertices; ++i) {
        for (int j = 0; j < vertices; ++j) {

            graph[i][j] = 0;
        }
    }

    // Read graph
    for (int i = 0; i < edges; ++i) {

        int u, v, w;

        fscanf(file, "%d %d %d", &u, &v, &w);

        graph[u][v] = w;
        graph[v][u] = w;

        edgeList[i].source = u;
        edgeList[i].destination = v;
        edgeList[i].weight = w;
        edgeList[i].order = i;
    }

    int source, destination;

    fscanf(file, "%d %d", &source, &destination);

    int removeU, removeV;

    fscanf(file, "%d %d", &removeU, &removeV);

    fclose(file);


    // Initial network analysis

    int primTree[vertices][vertices];
    int kruskalTree[vertices][vertices];

    printf("Shortest Path: ");

    dijkstra(vertices, graph, source, destination);

    Edge kruskalEdges[edges];

    for (int i = 0; i < edges; ++i) {
        kruskalEdges[i] = edgeList[i];
    }

    bool kruskalResult =
        kruskal(vertices, edges, kruskalEdges, kruskalTree);

    bool primResult =
        primMST(vertices, graph, primTree);


    printf("Kruskal Path:   ");

    if (kruskalResult) {
        printTreePath(vertices, kruskalTree, source, destination);
    } else {
        printf("Not Possible\n");
    }


    printf("Prim Path:      ");

    if (primResult) {
        printTreePath(vertices, primTree, source, destination);
    } else {
        printf("Not Possible\n");
    }


    // Remove specified edge

    printf("After Removing Edge (%d,%d):\n", removeU, removeV);

    graph[removeU][removeV] = 0;
    graph[removeV][removeU] = 0;

    Edge updatedEdges[edges];

    int updatedCount = 0;

    for (int i = 0; i < edges; ++i) {

        if (!((edgeList[i].source == removeU &&
               edgeList[i].destination == removeV) ||

              (edgeList[i].source == removeV &&
               edgeList[i].destination == removeU))) {

            updatedEdges[updatedCount++] = edgeList[i];
        }
    }


    // Updated shortest path

    printf("Updated Shortest Path: ");

    dijkstra(vertices, graph, source, destination);


    // Updated Kruskal path

    printf("Updated Kruskal Path:   ");

    bool updatedKruskal =
        kruskal(vertices, updatedCount,
                updatedEdges, kruskalTree);

    if (updatedKruskal) {

        printTreePath(vertices, kruskalTree,
                      source, destination);

    } else {

        printf("Not Possible\n");
    }


    // Updated Prim path

    printf("Updated Prim Path:      ");

    bool updatedPrim =
        primMST(vertices, graph, primTree);

    if (updatedPrim) {

        printTreePath(vertices, primTree,
                      source, destination);

    } else {

        printf("Not Possible\n");
    }

    return 0;
}