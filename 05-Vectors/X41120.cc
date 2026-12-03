// Vector muntanyos
// https://jutge.org/problems/X41120_ca

#include <iostream>
#include <vector>
using namespace std;

// pre: ---
// post: retorna un vector amb tots els cims (estrictament majors que els seus dos veïns)
vector<int> calcula_cims(const vector<int>& v) {
    vector<int> cims; // Vector buit que anirà creixent amb push_back
    // Comencem a i = 1 i acabem a v.size() - 2 perquè els extrems no tenen dos veïns
    for (int i = 1; i < int(v.size()) - 1; i++) {
        if (v[i - 1] < v[i] && v[i] > v[i + 1]) {
            cims.push_back(v[i]);
        }
    }
    return cims;
}

int main() {
    int n;
    cin >> n;

    vector<int> perfil(n);
    for (int i = 0; i < n; i++) {
        cin >> perfil[i];
    }

    const vector<int> cims = calcula_cims(perfil);

    // Mostrem quants cims hi ha i els llistem
    cout << cims.size() << ":";
    for (int i = 0; i < int(cims.size()); i++) {
        cout << ' ' << cims[i];
    }
    cout << endl;

    // Busquem els cims estrictament més alts que l'últim cim (cims.back())
    int quants = 0;
    for (int i = 0; i < int(cims.size()) - 1; i++) {
        if (cims[i] > cims.back()) {
            if (quants > 0) {
                cout << ' '; // Separem amb espai només a partir del segon
            }
            cout << cims[i];
            quants++;
        }
    }
    // Si no n'hi ha cap de més alt que l'últim, escrivim '-'
    cout << (quants == 0 ? "-" : "") << endl;
}
