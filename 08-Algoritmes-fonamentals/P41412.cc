// Ordenació per inserció
// https://jutge.org/problems/P41412_ca

#include <iostream>
#include <vector>
using namespace std;

// pre: ---
// post: ordena v de petit a gran in-place amb l'algorisme d'inserció (O(n^2))
void ordena_per_insercio(vector<double>& v) {
    // Inv: el prefix v[0..i-1] ja està ordenat
    for (int i = 1; i < int(v.size()); i++) {
        // Guardem l'element que volem inserir al seu lloc
        double x = v[i];
        int j = i;
        // Desplacem cap a la dreta tots els elements majors que x
        while (j > 0 && v[j - 1] > x) {
            v[j] = v[j - 1];
            j--;
        }
        // Col·loquem x al forat que hem obert
        v[j] = x;
    }
}

int main() {
    cout.setf(ios::fixed, ios::floatfield);
    cout.precision(4);
    int n;
    while (cin >> n) {
        vector<double> V(n);
        for (int i = 0; i < n; ++i) {
            cin >> V[i];
        }
        ordena_per_insercio(V);
        for (int i = 0; i < n; ++i) {
            cout << " " << V[i];
        }
        cout << endl;
    }
    return 0;
}
