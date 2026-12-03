// Comptant freqüències
// https://jutge.org/problems/P63414_ca

#include <iostream>
#include <vector>
using namespace std;

int main() {
    // Els nombres estan entre 10^9 i 10^9 + 1000 (1001 valors possibles).
    // Fem servir un vector de 1001 comptadors inicialitzats a 0 i desplacem l'índex
    // restant 1000000000 per no haver de reservar un vector gegant.
    vector<int> comptadors(1001, 0);

    int n, x;
    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> x;
        comptadors[x - 1000000000]++;
    }

    // Recorrem el vector de freqüències en ordre i mostrem només els que han aparegut (> 0)
    for (int i = 0; i < int(comptadors.size()); i++) {
        if (comptadors[i] > 0) {
            // Recuperem el valor original sumant el desplaçament 1000000000
            cout << (1000000000 + i) << " : " << comptadors[i] << endl;
        }
    }
}
