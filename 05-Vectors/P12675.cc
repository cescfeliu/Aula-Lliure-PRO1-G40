// Elements comuns
// https://jutge.org/problems/P12675_ca

#include <iostream>
#include <vector>
using namespace std;

// pre: n >= 0 i hi ha n enters a l'entrada
// post: retorna un vector amb els n enters llegits
vector<int> llegir_vector(int n) {
    vector<int> v(n);
    for (int i = 0; i < n; ++i) {
        cin >> v[i];
    }
    return v;
}

// pre: X i Y estan ordenats estrictament de petit a gran
// post: retorna quants elements tenen en comú X i Y en temps lineal O(n + m)
int elements_comuns(const vector<int>& X, const vector<int>& Y) {
    // Tècnica dels dos índexs: avancem per tots dos vectors a la vegada
    // sense necessitat de fer un doble bucle (que seria O(n * m) i faria TLE)
    int i = 0, j = 0, ncomuns = 0;
    while (i < int(X.size()) && j < int(Y.size())) {
        if (X[i] == Y[j]) {
            // Coincideixen: comptem 1 i avancem tots dos índexs
            ncomuns++;
            i++;
            j++;
        } else if (Y[j] < X[i]) {
            // El de Y és més petit: avancem j per intentar atrapar X[i]
            j++;
        } else {
            // El d'X és més petit: avancem i per intentar atrapar Y[j]
            i++;
        }
    }
    return ncomuns;
}

int main() {
    int n, m;
    while (cin >> m >> n) {
        vector<int> X = llegir_vector(m);
        vector<int> Y = llegir_vector(n);
        cout << elements_comuns(X, Y) << endl;
    }
    return 0;
}
