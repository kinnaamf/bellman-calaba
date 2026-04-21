#include <iostream>
#include <vector>
#include "../include/bellmanCalaba.h"

using namespace std;

int main() {
    int n;
    cout << "Numarul de varfuri = ";
    cin >> n;

    vector<vector<int>> M(n, vector<int>(n));

    cout << "Matricea ponderata de adiacenta (-1 pentru inf):\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> M[i][j];

            if (M[i][j] == -1) M[i][j] = INF;
        }
    }

    int start, finish;

    cout << "Varful pornirii: ";
    cin >> start;
    cout << "Varful destinatie: ";
    cin >> finish;

    int result = bellmanCalaba(M, start, finish);

    if (result == INF) cout << "Drumul nu exista";
    else cout << "Drumul minim = " << result;

    return 0;
}
