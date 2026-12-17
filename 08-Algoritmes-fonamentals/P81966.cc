// Cerca dicotòmica
// https://jutge.org/problems/P81966_ca

#include <iostream>
#include <vector>
using namespace std;

// pre: v està ordenat estrictament de petit a gran, i 0 <= esq, dre < v.size() (o esq > dre)
// post: retorna la posició de x dins v[esq..dre], o -1 si no hi és (cost O(log n))
int posicio(double x, const vector<double>& v, int esq, int dre) {
    // Cas base: la zona activa [esq..dre] és buida -> x no hi és
    if (v.empty() || esq > dre) {
        return -1;
    }
    int mig = (esq + dre) / 2;

    if (v[mig] < x) {
        // x és més gran que el del mig -> descartem la meitat esquerra [esq..mig]
        return posicio(x, v, mig + 1, dre);
    }
    if (v[mig] > x) {
        // x és més petit que el del mig -> descartem la meitat dreta [mig..dre]
        return posicio(x, v, esq, mig - 1);
    }
    // Cas base: l'hem trobat! (v[mig] == x)
    return mig;
}

int main() {
    int n;
    while (cin >> n) {
        vector<double> V(n);
        for (int i = 0; i < n; ++i) {
            cin >> V[i];
        }
        int t;
        cin >> t;
        while (t--) {
            double x;
            int esq, dre;
            cin >> x >> esq >> dre;
            cout << posicio(x, V, esq, dre) << endl;
        }
    }
    return 0;
}
