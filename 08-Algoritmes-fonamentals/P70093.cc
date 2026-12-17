// Fusió de taules
// https://jutge.org/problems/P70093_ca

#include <iostream>
#include <vector>
using namespace std;

// pre: a i b estan ordenats de petit a gran
// post: retorna un vector ordenat amb tots els elements de a i b en temps lineal O(n + m)
vector<double> fusio(const vector<double>& a, const vector<double>& b) {
    const int n = a.size(), m = b.size();
    vector<double> result(n + m);

    // Tècnica dels dos índexs: i apunta al següent d'a, j al següent de b, k al resultat
    int i = 0, j = 0, k = 0;
    while (k < n + m) {
        if (i >= n) {
            // S'ha acabat el vector a: copiem el que queda de b
            result[k++] = b[j++];
        } else if (j >= m) {
            // S'ha acabat el vector b: copiem el que queda d'a
            result[k++] = a[i++];
        } else if (a[i] <= b[j]) {
            // El d'a és més petit o igual: el posem al resultat i avancem i
            result[k++] = a[i++];
        } else {
            // El de b és més petit: el posem al resultat i avancem j
            result[k++] = b[j++];
        }
    }
    return result;
}

int main() {
    vector<double> a = {1, 2, 3, 4, 4, 4};
    vector<double> b = {3, 3, 3, 6, 7, 8, 9, 10, 11};
    vector<double> c = fusio(a, b);
    for (int i = 0; i < int(c.size()); ++i) {
        cout << c[i] << ' ';
    }
    cout << endl;
}
