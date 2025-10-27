#include <iostream>
#include <vector>
#include <climits>
using namespace std;

#define INF INT_MAX
#define SIZE 5

void printMatrix(int matrix[][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++)
            cout << (matrix[i][j] == INF ? "INF " : to_string(matrix[i][j]) + " ");
        cout << endl;
    }
}

int reduceMatrix(int m[][SIZE]) {
    int cost = 0;

    // Row reduction
    for (int i = 0; i < SIZE; i++) {
        int rowMin = INF;
        for (int j = 0; j < SIZE; j++)
            rowMin = min(rowMin, m[i][j]);
        if (rowMin != INF && rowMin > 0) {
            cost += rowMin;
            for (int j = 0; j < SIZE; j++)
                if (m[i][j] != INF) m[i][j] -= rowMin;
        }
    }

    // Column reduction
    for (int j = 0; j < SIZE; j++) {
        int colMin = INF;
        for (int i = 0; i < SIZE; i++)
            colMin = min(colMin, m[i][j]);
        if (colMin != INF && colMin > 0) {
            cost += colMin;
            for (int i = 0; i < SIZE; i++)
                if (m[i][j] != INF) m[i][j] -= colMin;
        }
    }

    return cost;
}

void dfs(int node, int cost, vector<int>& path, vector<bool>& visited,
         int matrix[][SIZE], int& minCost, vector<int>& bestPath) {
    if (path.size() == SIZE) {
        cost += matrix[node][path[0]]; // Return to start
        if (cost < minCost) {
            minCost = cost;
            bestPath = path;
        }
        return;
    }

    for (int next = 0; next < SIZE; next++) {
        if (!visited[next] && matrix[node][next] != INF) {
            visited[next] = true;
            path.push_back(next);
            dfs(next, cost + matrix[node][next], path, visited, matrix, minCost, bestPath);
            path.pop_back();
            visited[next] = false;
        }
    }
}

void branchAndBound(int matrix[][SIZE]) {
    vector<int> path = {0}, bestPath;
    vector<bool> visited(SIZE, false);
    visited[0] = true;

    int minCost = INF;
    dfs(0, 0, path, visited, matrix, minCost, bestPath);

    // ✅ Formatted output
    cout << "\nPath: ";
    for (size_t i = 0; i < bestPath.size(); i++) {
        cout << bestPath[i] + 1;
        if (i != bestPath.size() - 1) cout << " -> ";
    }
    cout << " -> " << bestPath[0] + 1;  // return to start
    cout << "\nMinimum cost: " << minCost << endl;
}

int main() {
    int matrix[SIZE][SIZE];
    cout << "Enter adjacency matrix (5x5) [use -1 for INF]:\n";

    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++) {
            int val; cin >> val;
            matrix[i][j] = (val == -1 ? INF : val);
        }

    cout << "\nOriginal Matrix:\n";
    printMatrix(matrix);

    int cost = reduceMatrix(matrix);
    cout << "\nReduced Matrix (Cost " << cost << "):\n";
    printMatrix(matrix);

    branchAndBound(matrix);
}
