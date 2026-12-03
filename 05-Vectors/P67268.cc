// Inversió de seqüències
// https://jutge.org/problems/P67268_ca

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    // Llegim múltiples seqüències fins a final d'entrada
    while (cin >> n) {
        // Necessitem guardar la seqüència en un vector per poder-la imprimir del revés
        vector<int> seq(n);
        for (int i = 0; i < n; i++) {
            cin >> seq[i];
        }

        // Vigilem el cas n == 0: només imprimim si hi ha almenys un element
        if (n > 0) {
            // Imprimim l'últim element sense espai davant i la resta precedits d'un espai
            // per evitar espais sobrants al final de la línia
            cout << seq[n - 1];
            for (int i = n - 2; i >= 0; i--) {
                cout << ' ' << seq[i];
            }
        }
        cout << endl;
    }
}
