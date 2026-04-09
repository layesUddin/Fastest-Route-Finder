#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <string>
using namespace std;

const int INF = 1e9;

class Graph {
public:
    int vertices;
    unordered_map<string, int> cityToIndex;
    unordered_map<int, string> indexToCity;

    vector<vector<pair<int, int>>> adjacent_list;
    vector<tuple<int, int, int>> edges;

    Graph(int vertices) {
        this->vertices = vertices;
        adjacent_list.resize(vertices);
    }

    void setCity(string name, int index) {
        cityToIndex[name] = index;
        indexToCity[index] = name;
    }

    void setEdge(string from, string to, int weight) {
        int start = cityToIndex[from];
        int finish = cityToIndex[to];
        adjacent_list[start].push_back({finish, weight});
        edges.push_back({start, finish, weight});
    }
};

// Dijkstra's algorithm using min-heap (priority queue)
pair<vector<int>, vector<int>> dijkstras_algorithm(Graph& graph, int source) {
    vector<int> distance(graph.vertices, INF);
    vector<int> parent(graph.vertices, -1);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> minHeap;

    distance[source] = 0;
    minHeap.push({0, source});

    while (!minHeap.empty()) {
        int current_distance = minHeap.top().first;
        int current = minHeap.top().second;
        minHeap.pop();

        for (auto& next_neighbor : graph.adjacent_list[current]) {
            int neighbor = next_neighbor.first;
            int weight = next_neighbor.second;

            // Relaxation step
            if (distance[current] + weight < distance[neighbor]) {
                distance[neighbor] = distance[current] + weight;
                parent[neighbor] = current;
                minHeap.push({distance[neighbor], neighbor});
            }
        }
    }

    return {distance, parent};
}

// Bellman-Ford algorithm for graphs with negative weights (no negative cycles)
pair<vector<int>, vector<int>> bellmanFord_algorithm(Graph& graph, int source) {
    vector<int> distance(graph.vertices, INF);
    vector<int> parent(graph.vertices, -1);

    distance[source] = 0;

    // Relax all edges (V-1) times
    for (int i = 0; i < graph.vertices - 1; i++) {
        for (auto& [u, v, w] : graph.edges) {
            if (distance[u] != INF && distance[u] + w < distance[v]) {
                distance[v] = distance[u] + w;
                parent[v] = u;
            }
        }
    }

    return {distance, parent};
}

// Floyd-Warshall: all-pairs shortest paths; extract single-source info
pair<vector<int>, vector<int>> floydWarshall_singleSource(Graph& graph, int source) {
    int V = graph.vertices;
    vector<vector<int>> dist(V, vector<int>(V, INF));
    vector<vector<int>> next(V, vector<int>(V, -1));

    for (int i = 0; i < V; ++i)
        dist[i][i] = 0;

    for (int u = 0; u < V; ++u) {
        for (auto& [v, w] : graph.adjacent_list[u]) {
            dist[u][v] = w;
            next[u][v] = u;
        }
    }

    // Core Floyd-Warshall triple loop
    for (int k = 0; k < V; ++k) {
        for (int i = 0; i < V; ++i) {
            for (int j = 0; j < V; ++j) {
                if (dist[i][k] < INF && dist[k][j] < INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[k][j];
                }
            }
        }
    }

    vector<int> distance = dist[source];
    vector<int> parent(V, -1);
    for (int j = 0; j < V; ++j) {
        if (j != source && next[source][j] != -1) {
            parent[j] = next[source][j];
        }
    }

    return {distance, parent};
}

// Recursively prints the path from source to destination
void print_path(vector<int>& parent, int destination, Graph& graph) {
    if (parent[destination] == -1) {
        cout << graph.indexToCity[destination];
        return;
    }
    print_path(parent, parent[destination], graph);
    cout << "-> " << graph.indexToCity[destination];
}

// Prints the path and distance if reachable
void print_path_distance(pair<vector<int>, vector<int>> result, int source, int destination, Graph& graph) {
    vector<int> distance = result.first;
    vector<int> parent = result.second;

    if (distance.empty()) {
        cout << "No result due to negative weight cycle...." << endl;
        return;
    }
    if (distance[destination] == INF) {
        cout << "No path exists from " << graph.indexToCity[source] << " to " << graph.indexToCity[destination] << endl;
        return;
    } else {
        cout << "Shortest distance: " << distance[destination] << endl;
        cout << "Path: ";
        print_path(parent, destination, graph);
        cout << endl;
    }
}

int main() {
    int vertices, edges;
    cout << "Enter the number of cities: ";
    cin >> vertices;
    Graph graph(vertices);

    cout << "Enter the name of the cities: " << endl;
    for (int i = 0; i < vertices; i++) {
        string name;
        cin >> name;
        graph.setCity(name, i);
    }

    cout << "Enter the number of roads: ";
    cin >> edges;
    cout << "Enter the connections: (city1 city2 distance) " << endl;
    for (int i = 0; i < edges; i++) {
        string city1, city2;
        int distance;
        cin >> city1 >> city2 >> distance;

        // Reject negative weights for Dijkstra and Floyd-Warshall
        if (distance < 0) {
            cout << "Negative distance is not acceptable!!! Try again" << endl;
            --i;
            continue;
        }

        graph.setEdge(city1, city2, distance);
    }

    string source, destination;
    cout << "Enter source city: ";
    cin >> source;
    cout << "Enter destination city: ";
    cin >> destination;

    int from = graph.cityToIndex[source];
    int to = graph.cityToIndex[destination];

    cout << "Dijkstra's Algorithm: " << endl;
    print_path_distance(dijkstras_algorithm(graph, from), from, to, graph);
    cout << "Time Complexity for Dijkstra's Algorithm: O((V+E)logV)" << endl;

    cout << "Bellman-Ford Algorithm: " << endl;
    print_path_distance(bellmanFord_algorithm(graph, from), from, to, graph);
    cout << "Time Complexity for Bellman-Ford Algorithm: O(V⋅E)" << endl;

    cout << "\nFloyd-Warshall Algorithm: " << endl;
    print_path_distance(floydWarshall_singleSource(graph, from), from, to, graph);
    cout << "Time Complexity for Floyd-Warshall Algorithm: O(V^3)" << endl;

    return 0;
}
