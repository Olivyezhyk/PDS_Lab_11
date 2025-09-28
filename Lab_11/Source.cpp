#include "Graph.h"
#include <Windows.h>
#include <fstream>

bool readGraphFromFile(const string& filePath, Graph& graph) {
    ifstream file(filePath);
    if (!file.is_open()) {
        cerr << "Failed to open the file. Check the path." << endl;
        return false;
    }

    unsigned int n, m;
    file >> n >> m;

    if (n <= 0 || m <= 0) {
        cerr << "The number of vertices and edges must be greater than zero." << endl;
        return false;
    }

    graph = Graph(n);

    for (int i = 0; i < m; i++) {
        unsigned int begin, end, weight;
        if (!(file >> begin >> end >> weight)) {
            cerr << "Error while reading an edge." << endl;
            return false;
        }
        if (begin < 1 || begin > n || end < 1 || end > n) {
            cerr << "Error: invalid edge indices: "
                << begin << " -> " << end << endl;
        }
        graph.addEdge(begin, end, weight);
    }
    file.close();
    return true;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string graphReadPath;
    Graph graph(0);

    cout << "Enter the path to the graph file to determine the shortest "
        << "distances between all pairs of vertices in the graph "
        << "using the Floyd-Warshall algorithm:";

    getline(cin, graphReadPath);

    if (readGraphFromFile(graphReadPath, graph))
        graph.printAdjVertices();
    else {
        cerr << "Error while reading the file." << endl;
        return -1;
    }

    graph.floydWarshall();
    graph.printDistances();

    unsigned int start, end;

    cout << "Enter the start vertex: ";
    cin >> start;
    if (cin.fail()) {
        cout << "Invalid input for the start vertex." << endl;
        return -2;
    }

    cout << "Enter the end vertex: ";
    cin >> end;
    if (cin.fail()) {
        cout << "Invalid input for the end vertex." << endl;
        return -3;
    }

    if (start < 1 || start > graph.adjList.size()
        || end < 1 || end > graph.adjList.size()
        ) {
        cout << "Start or end vertex for the search is out of graph bounds." << endl;
        return -4;
    }

    PathInfo pathInfo = graph.getPath(start - 1, end - 1);
    if (!pathInfo.path.empty()) {
        cout << "The shortest path between vertices "
            << start << " and " << end << " with length "
            << pathInfo.distance << " is the following path:" << endl
            << "[";
        for (size_t i = 0; i < pathInfo.path.size(); i++) {
            cout << pathInfo.path[i];
            if (i < pathInfo.path.size() - 1) {
                cout << " -> ";
            }
        }
        cout << "]" << endl;
    }
    else {
        cout << "There is no path between vertices "
            << start << " and " << end << endl;
    }
    return 0;
}
