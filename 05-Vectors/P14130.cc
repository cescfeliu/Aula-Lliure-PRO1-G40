// Igual a l'últim
// https://jutge.org/problems/P14130_ca

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;

    // Creem un vector de mida n per guardar tota la seqüència
    vector<int> seq(n);
    for (int i = 0; i < n; i++) {
        cin >> seq[i];
    }

    // L'últim element és a la posició n - 1 (o seq.back())
    const int ultim = seq.back();
    int iguals_a_lultim = 0;

    // Recorrem fins a n - 1 (excloent l'últim, per no comptar-lo a ell mateix!)
    for (int i = 0; i < int(seq.size()) - 1; i++) {
        if (seq[i] == ultim) {
            iguals_a_lultim++;
        }
    }

    cout << iguals_a_lultim << endl;
}
