// Posició del màxim
// https://jutge.org/problems/P29094_ca

#include <iostream>
#include <vector>
using namespace std;

// pre: 0 <= m < v.size()
// post: retorna la posició de l'element màxim dins del prefix v[0..m]
//       (en cas d'empat, la posició més petita)
int posicio_maxim(const vector<double>& v, int m) {
    if (v.empty()) {
        return -1;
    }
    // Suposem inicialment que el màxim és a la posició 0
    int imax = 0;
    for (int i = 1; i <= m; i++) {
        // Només actualitzem si és estrictament major (>), així en cas d'empat
        // mantenim l'índex més petit
        if (v[i] > v[imax]) {
            imax = i;
        }
    }
    return imax;
}

int main() {
    int m, n;
    while (cin >> m >> n) {
        vector<double> V(n);
        for (int i = 0; i < n; ++i)
            cin >> V[i];
        cout << posicio_maxim(V, m) << endl;
    }
    return 0;
}
