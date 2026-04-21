#include <iostream>
#include <iomanip>
#include "../include/bellmanCalaba.h"

using namespace std;

void printVector(const vector<int>& v, int step) {
    cout << "V^" << step << ":\t";

    for (int x : v) {
        if (x == INF) cout << "inf\t";
        else cout << x << '\t';
    }

    cout << '\n';
}

void printMatrix(const vector<vector<int>>&M) {
    for (int i = 0; i < M.size(); i++) {
        cout << "\tx" << i;
    }

    cout << '\n';

    for (int i = 0; i < M.size(); i++) {
        cout << "x" << i << '\t';

        for (int j = 0; j < M.size(); j++) {
            if (M[i][j] != INF) cout << M[i][j] << '\t';
            else wcout << "inf\t";
        }
        cout << '\n';
    }
}

int bellmanCalaba(vector<vector<int> > M, int start, int finish) {
    int n = M.size();

    vector<int> dist(n, INF);
    dist[finish] = 0;

    vector<vector<int>>steps;
    steps.push_back(dist);

    bool modified;
    int step = 0;

    do {
        modified = false;
        vector<int> newDist = dist;

        for (int i = 0; i < n; i++) {
            if (i == finish) continue;

            for (int j = 0; j < n; j++) {
                if (M[i][j] != INF && newDist[j] != INF) {
                    if (newDist[i] > M[i][j] + newDist[j]) {
                        newDist[i] = M[i][j] + newDist[j];

                        modified = true;
                    }
                }
            }
        }

        dist = newDist;
        step++;
        steps.push_back(dist);
    } while (modified);

    printMatrix(M);

    for (int i = 0; i < steps.size(); i++) {
        printVector(steps[i], i);
    }

    vector<int> path;
    int current = start;

    path.push_back(current);

    while (current != finish) {
        bool found = false;

        for (int j = 0; j < n; j++) {
            if (j == current) continue;

            if (M[current][j] != INF) {
                if (dist[current] == M[current][j] + dist[j]) {
                    cout << "\nV" << current + 1 << " - V" << j + 1
                    << " = " << dist[current] << " - " << dist[j]
                    << " = " << M[current][j];

                    current = j;
                    path.push_back(current);

                    found = true;
                    break;
                }
            }
        }

        if (!found) break;
    }

    cout << "\nDrumul gasit: ";

    for (int i = 0; i < path.size(); i++) {
        cout << 'x' << path[i] + 1;

        if (i != path.size() - 1)
            cout << " -> ";
    }

    cout << '\n';

    return dist[start];
}
