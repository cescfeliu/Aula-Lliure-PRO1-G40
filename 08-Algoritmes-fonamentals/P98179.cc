// Inserció en taula ordenada
// https://jutge.org/problems/P98179_ca

#include <iostream>
#include <vector>
using namespace std;

// pre: v no és buit i v[0..v.size()-2] ja està ordenat de petit a gran
// post: deixa tot el vector v ordenat inserint l'últim element al seu lloc
void insereix(vector<double>& v) {
    int i = int(v.size()) - 1;
    // IMPORTANT: posem i > 0 primer! Per avaluació en curtcircuit,
    // quan i == 0 no s'accedeix a v[-1].
    while (i > 0 && v[i] < v[i - 1]) {
        swap(v[i], v[i - 1]);
        i--;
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
        insereix(V);
        for (int i = 0; i < n; ++i) {
            cout << " " << V[i];
        }
        cout << endl;
    }
    return 0;
}
